#include <stdio.h>
#include <unistd.h>
#include <time.h>

#define NUM_SYSCALLS 1000

int main() {
    struct timespec start, end;
    long i;

    // Get start time
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (i = 0; i < NUM_SYSCALLS; i++) {
        getpid();  // System call
    }

    // Get end time
    clock_gettime(CLOCK_MONOTONIC, &end);

    // Calculate elapsed time in nanoseconds
    long elapsed_ns = (end.tv_sec - start.tv_sec) * 1000000000L + (end.tv_nsec - start.tv_nsec);

    printf("Time taken for %d getpid() syscalls: %ld ns\n", NUM_SYSCALLS, elapsed_ns);
    printf("Average time per syscall: %.2f ns\n", (double)elapsed_ns / NUM_SYSCALLS);

    return 0;
}
