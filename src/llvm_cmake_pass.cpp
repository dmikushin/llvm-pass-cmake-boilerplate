#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Module.h"
#include "llvm/Pass.h"
#include "llvm/Transforms/Utils/BasicBlockUtils.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/PassRegistry.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/IR/PassManager.h"

using namespace llvm;

namespace {
  class FLOPCounterPass : public PassInfoMixin<FLOPCounterPass> {
    bool debug = false;
  public:
    FLOPCounterPass() {
      if (getenv("FLOP_COUNTER_DEBUG")) debug = true;
    }

    PreservedAnalyses run(Module &M, ModuleAnalysisManager &MAM) {
      LLVMContext &Context = M.getContext();
      IRBuilder<> Builder(Context);

      // Create or get the global variable
      GlobalVariable *FLOPCount = new GlobalVariable(
          M, Type::getInt64Ty(Context), false, GlobalValue::ExternalLinkage,
          ConstantInt::get(Type::getInt64Ty(Context), 0), "totalFLOPs");

      for (Function &F : M) {
        for (BasicBlock &BB : F) {
          for (Instruction &I : BB) {
            Type *InstType = I.getType();
            if (InstType->isFloatingPointTy() || 
                (InstType->isVectorTy() && InstType->getScalarType()->isFloatingPointTy())) {
              // Check for arithmetic operations
              if (I.getOpcode() == Instruction::FAdd ||
                  I.getOpcode() == Instruction::FSub ||
                  I.getOpcode() == Instruction::FMul ||
                  I.getOpcode() == Instruction::FDiv) {
                // Determine the number of operations
                unsigned NumOps = InstType->isVectorTy() ? ::llvm::cast<::llvm::FixedVectorType>(InstType)->getNumElements() : 1;

                // Insert increment operation
                Builder.SetInsertPoint(&I);
                LoadInst *Load = Builder.CreateLoad(FLOPCount->getValueType(), FLOPCount);
                Value *Inc = Builder.CreateAdd(Load, ConstantInt::get(Type::getInt64Ty(Context), NumOps));
                Builder.CreateStore(Inc, FLOPCount);
              }
            }

            // Check for standard math functions
            if (auto *Call = dyn_cast<CallInst>(&I)) {
              Function *Callee = Call->getCalledFunction();
              if (Callee && Callee->isIntrinsic()) {
                unsigned NumOps = 0;
                switch (Callee->getIntrinsicID()) {
                  case Intrinsic::sin:
                  case Intrinsic::cos:
                  case Intrinsic::exp:
                  case Intrinsic::pow:
                  case Intrinsic::log:
                  case Intrinsic::log2:
                  case Intrinsic::log10:
                  case Intrinsic::sqrt:
                    // Determine the number of operations
                    NumOps += InstType->isVectorTy() ? ::llvm::cast<::llvm::FixedVectorType>(InstType)->getNumElements() : 1;
                  case Intrinsic::fma:
                  case Intrinsic::fmuladd:
                    NumOps += 2 * (InstType->isVectorTy() ? ::llvm::cast<::llvm::FixedVectorType>(InstType)->getNumElements() : 1);
                    break;
                  default:
                    break;
                }

                // Insert increment operation
                Builder.SetInsertPoint(&I);
                LoadInst *Load = Builder.CreateLoad(FLOPCount->getValueType(), FLOPCount);
                Value *Inc = Builder.CreateAdd(Load, ConstantInt::get(Type::getInt64Ty(Context), NumOps));
                Builder.CreateStore(Inc, FLOPCount);
              }
            }
          }
        }
      }
      
      if (debug) {
        // Dump IR for the Module.
        M.print(llvm::errs(), nullptr);
      }
      
      auto PA = PreservedAnalyses::all();
      return PA;
    }
  };
}

extern "C" ::llvm::PassPluginLibraryInfo LLVM_ATTRIBUTE_WEAK
llvmGetPassPluginInfo() {
  return {LLVM_PLUGIN_API_VERSION, "FLOPCounterPass", "v0.1",
          /* lambda to insert our pass into the pass pipeline. */
          [](PassBuilder &PB) {
            PB.registerOptimizerLastEPCallback(
                [](ModulePassManager &MPM, OptimizationLevel OL) {
                  MPM.addPass(FLOPCounterPass());
                });
          }};
 }

std::string FLOPCounterPassVersion()
{
	return "\"alpha\"";
}

