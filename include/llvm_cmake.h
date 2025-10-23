#ifndef FLOP_COUNTER_H
#define FLOP_COUNTER_H

#include "llvm_cmake_pass_version.h"

#include <inttypes.h>

#ifdef __cplusplus
extern "C"
{
#endif

struct FlopCount;
typedef struct FlopCount* flop_count;

void flop_count_begin();
flop_count flop_count_end();
uint64_t flop_count_total(flop_count result);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // FLOP_COUNTER_H

