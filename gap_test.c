/**
 * @brief An implementation of gap test for `rand` function from glibc.
 * The `arc4random` function is used as a reference generator.
 * @copyright Written by A.L. Voskov, released into the public domain.
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <sys/random.h>

int main()
{
    const size_t gap_len_max = 1000;
    long long prev_gap = -1;
    long long *freq = calloc(gap_len_max + 1, sizeof(long long));
    srand(arc4random());
    for (long long i = 0; i < 1LL << 31; i++) {
        const uint32_t u = (uint32_t)rand();
        //const uint32_t u = (uint32_t)arc4random() >> 1;
        if (u >> 21 == 0) {
            if (prev_gap != -1) {
                long long gap_len = i - prev_gap - 1;
                if (gap_len <= (long long) gap_len_max) {
                    freq[gap_len]++;
                }
            }
            prev_gap = i;
        }
    }
    FILE *fp = fopen("out.csv", "wt");
    if (fp == NULL) {
        fprintf(stderr, "Cannot open the output file. Using stdout\n");
        fp = stdout;
    }
    for (size_t i = 0; i <= gap_len_max; i++) {
        fprintf(fp, "%ld,%ld\n", (unsigned long) i, (unsigned long) freq[i]);
    }
    if (fp != stdout) {
        fclose(fp);
    }
    free(freq);
    return 0;
}
