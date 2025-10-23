#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "llvm_cmake.h"

void saxpy(int n, float a, float *x, float *y)
{
	flop_count_begin();

    for (int i = 0; i < n; i++) {
        y[i] = a * x[i] + y[i];
    }

	flop_count result = flop_count_end();
	
    printf("%" PRIu64 " FLOPS\n", flop_count_total(result));
    free(result);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <n>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);

    float *x = (float *)malloc(n * sizeof(float));
    float *y = (float *)malloc(n * sizeof(float));

    if (x == NULL || y == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    srand(time(NULL));

    float a = (double)rand() / RAND_MAX;

    for (int i = 0; i < n; i++) {
        x[i] = (double)rand() / RAND_MAX;
        y[i] = (double)rand() / RAND_MAX;
    }
	
    saxpy(n, a, x, y);

    free(x);
    free(y);

    return 0;
}

