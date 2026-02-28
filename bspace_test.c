/**
 * @brief An implementation of birthday spacings test for `rand` and `lrand48`
 * functions from glibc. Some other generators including the OS-level CSPRNG
 * were added.
 * @copyright Written by A.L. Voskov, released into the public domain.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
#include <sys/random.h>

typedef uint32_t(*randfunc_t)();
typedef void(*arrayfunc_t)(uint64_t *, size_t, randfunc_t);

uint32_t rand_env()     { return (uint32_t) rand(); }
uint32_t lrand48_env()  { return (uint32_t) lrand48(); }

uint32_t csprng_env()
{
    static uint32_t x[64], pos = 64;
    if (pos == 64) {
        pos = 0;
        if (getrandom(x, 256, 0) == -1) {
            fprintf(stderr, "getrandom failure\n");
            exit(1);
        }
    }
    return x[pos++] >> 1;
}

uint32_t rwc_env()
{
    static uint32_t x = 0, y = 0, z = 0, c = 12345;
    const uint64_t prod = 29386U * ((uint64_t)y + z) + c;
    z = y; y = x;
    x = (uint32_t) prod; c = (uint32_t) (prod >> 32);
    return x >> 1;
}

uint32_t lcg64_env()
{
    static uint64_t x = 0;
    x = 6906969069U * x + 123456789U;
    return (uint32_t) (x >> 33);
}

int cmp_u64(const void *aptr, const void *bptr)
{
    const uint64_t a = *((const uint64_t *)aptr);
    const uint64_t b = *((const uint64_t *)bptr);
    if (a > b)       { return 1; }
    else if (a == b) { return 0; }
    else             { return -1; }
}

size_t calc_npoints(double lambda, double nvariants)
{
    return (size_t) pow(nvariants * 4.0 * lambda, 1.0 / 3.0);
}

void fill_array_1d(uint64_t *x, size_t len, randfunc_t rand_func)
{
    for (size_t i = 0; i < len; i++) { x[i] = rand_func(); }
}

void fill_array_2d(uint64_t *x, size_t len, randfunc_t rand_func)
{
    for (size_t i = 0; i < len; i++) {
        x[i] = rand_func(); x[i] <<= 31;
        x[i] |= rand_func();
    }
}

void fill_array_8d(uint64_t *x, size_t len, randfunc_t rand_func)
{
    for (size_t i = 0; i < len; i++) {
        x[i] = 0;
        for (size_t j = 0; j < 8; j++) {
            x[i] <<= 8; x[i] |= rand_func() & 0xFF;
        }
    }
}

unsigned long calc_bspace_ndups(uint64_t *x, size_t len)
{
    qsort(x, len, sizeof(uint64_t), cmp_u64);
    for (size_t i = 0; i < len - 1; i++) { x[i] -= x[i + 1]; }
    unsigned long ndups = 0;
    qsort(x, len - 1, sizeof(uint64_t), cmp_u64);
    for (size_t i = 0; i < len - 2; i++) {
        if (x[i] == x[i + 1]) { ndups++; }
    }
    return ndups;
}

double normcdf(double x)
{
    return 0.5 * (1.0 + erf(x / sqrt(2)));
}

double calc_probability(unsigned long ndups, unsigned int nsamples, double lambda)
{
    const double mean = lambda * (double)nsamples;
    const double std = sqrt(mean);
    return normcdf(((double)ndups - mean) / std);
}

void run_bspace(double lambda, unsigned int nsamples, double nvariants,
    arrayfunc_t fill_array_func, randfunc_t rand_func)
{
    const size_t npoints = calc_npoints(lambda, nvariants);
    unsigned long ndups = 0;
    uint64_t *x = calloc(npoints, sizeof(uint64_t));
    for (unsigned int i = 0; i < nsamples; i++) {
        fill_array_func(x, npoints, rand_func);
        ndups += calc_bspace_ndups(x, npoints);
    }
    const double p = calc_probability(ndups, nsamples, lambda);
    printf("ndups: %lu; p = %g; 1 - p = %g\n", ndups, p, 1.0 - p);
    free(x);
}

typedef struct {
    const char *name;
    randfunc_t func;
} gen_descr_t;

int main()
{
    const double lambda = 8.0;
    const gen_descr_t gens[] = {
        {"rand", rand_env}, {"lrand48", lrand48_env}, {"lcg64", lcg64_env},
        {"rwc", rwc_env},   {"csprng", csprng_env},   {NULL, NULL}
    };
    srand(arc4random());
    srand48(arc4random());
    for (int i = 0; gens[i].name != NULL; i++) {
        printf("Generator %s:\n", gens[i].name);
        printf("  bspace_1d: ");
        run_bspace(lambda, 300, pow(2.0, 31.0), fill_array_1d, gens[i].func);
        printf("  bspace_2d: ");
        run_bspace(lambda, 3,   pow(2.0, 62.0), fill_array_2d, gens[i].func);
        printf("  bspace_8d: ");
        run_bspace(lambda, 3,   pow(2.0, 64.0), fill_array_8d, gens[i].func);
    }
    return 0;
}
