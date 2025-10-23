#include "llvm_cmake.h"

#include <stdlib.h>

// Global variable that matches the one created by the LLVM pass
uint64_t totalFLOPs = 0;

struct FlopCount
{
	uint64_t totalFLOPs;
};

void flop_count_begin()
{
	totalFLOPs = 0;
}

flop_count flop_count_end()
{
	FlopCount* result = reinterpret_cast<FlopCount*>(malloc(sizeof(*result)));
	result->totalFLOPs = totalFLOPs;
	return result;
}

uint64_t flop_count_total(flop_count result)
{
	return result->totalFLOPs;
}

