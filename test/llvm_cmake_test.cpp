// Compile with Clang and FLOPCounterPass enabled to get the correct values of totalFLOPs!
#include "llvm_cmake.h"

#include <gtest/gtest.h>
#include <cmath>

TEST(MathOperations, BasicArithmetic) {
	flop_count_begin();

    float a = 1.0f, b = 2.0f, c = 3.0f;
    float result = 0.0f;

    // Basic arithmetic operations
    result += a + b; // 2 FLOP
    result *= c;     // 1 FLOP
    result -= a;     // 1 FLOP
    result /= b;     // 1 FLOP

	flop_count flops = flop_count_end();
    EXPECT_EQ(flop_count_total(flops), 5); // 5 FLOPs for basic arithmetic
    free(flops);
}

TEST(MathOperations, IntrinsicOperations) {
	flop_count_begin();

    float result = 0.5f;

    // Intrinsic operations
    result += std::sin(result);  // 1 FLOP
    result += std::cos(result);  // 1 FLOP
    result += std::exp(result);  // 1 FLOP
    result += std::log(result);  // 1 FLOP
    result += std::sqrt(result); // 1 FLOP

	flop_count flops = flop_count_end();
    EXPECT_EQ(flop_count_total(flops), 5); // 5 FLOPs for basic arithmetic
    free(flops);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

