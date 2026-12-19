#define _GNU_SOURCE

#include <math.h>
#include <omp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>

static void copy_kernel(size_t n, double *dst, const double *src) {
#pragma omp parallel for schedule(static)
    for (size_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

static void scale_kernel(size_t n, double scalar, double *dst,
                         const double *src) {
#pragma omp parallel for schedule(static)
    for (size_t i = 0; i < n; ++i) {
        dst[i] = scalar * src[i];
    }
}

static void add_kernel(size_t n, double *dst, const double *a,
                       const double *b) {
#pragma omp parallel for schedule(static)
    for (size_t i = 0; i < n; ++i) {
        dst[i] = a[i] + b[i];
    }
}

static void triad_kernel(size_t n, double scalar, double *dst,
                         const double *a, const double *b) {
#pragma omp parallel for schedule(static)
    for (size_t i = 0; i < n; ++i) {
        dst[i] = a[i] + scalar * b[i];
    }
}

static double best_bandwidth(size_t n, size_t repeats, size_t inner_repeats,
                             double bytes_per_element, void (*kernel)(void),
                             void *arg) {
    (void)arg;
    double best = INFINITY;
    for (size_t repeat = 0; repeat < repeats; ++repeat) {
        double start = omp_get_wtime();
        for (size_t inner = 0; inner < inner_repeats; ++inner) {
            kernel();
        }
        double elapsed = omp_get_wtime() - start;
        if (elapsed < best) {
            best = elapsed;
        }
    }
    double bytes = (double)n * bytes_per_element * (double)inner_repeats;
    return bytes / best / 1.0e9;
}

static size_t env_size(const char *name, size_t fallback) {
    const char *value = getenv(name);
    if (value == NULL || *value == '\0') {
        return fallback;
    }
    char *end = NULL;
    unsigned long long parsed = strtoull(value, &end, 10);
    if (end == value || *end != '\0' || parsed == 0) {
        fprintf(stderr, "%s is invalid\n", name);
        exit(2);
    }
    return (size_t)parsed;
}

static size_t g_n;
static double *g_a;
static double *g_b;
static double *g_c;
static const double g_scalar = 3.0;

static void run_copy(void) {
    copy_kernel(g_n, g_c, g_a);
}

static void run_scale(void) {
    scale_kernel(g_n, g_scalar, g_b, g_c);
}

static void run_add(void) {
    add_kernel(g_n, g_c, g_a, g_b);
}

static void run_triad(void) {
    triad_kernel(g_n, g_scalar, g_a, g_b, g_c);
}

int main(void) {
    g_n = env_size("BENCH_ELEMENTS", 268435456ULL);
    size_t repeats = env_size("BENCH_REPEATS", 5);
    size_t inner_repeats = env_size("BENCH_INNER_REPEATS", 3);
    size_t bytes = g_n * sizeof(double);

    g_a = mmap(NULL, bytes, PROT_READ | PROT_WRITE,
               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    g_b = mmap(NULL, bytes, PROT_READ | PROT_WRITE,
               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    g_c = mmap(NULL, bytes, PROT_READ | PROT_WRITE,
               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (g_a == MAP_FAILED || g_b == MAP_FAILED || g_c == MAP_FAILED) {
        fprintf(stderr, "allocation failed\n");
        return 2;
    }
    madvise(g_a, bytes, MADV_HUGEPAGE);
    madvise(g_b, bytes, MADV_HUGEPAGE);
    madvise(g_c, bytes, MADV_HUGEPAGE);

#pragma omp parallel for schedule(static)
    for (size_t i = 0; i < g_n; ++i) {
        g_a[i] = 1.0;
        g_b[i] = 2.0;
        g_c[i] = 0.0;
    }

    run_copy();
    run_scale();
    run_add();
    run_triad();

    double copy = best_bandwidth(g_n, repeats, inner_repeats, 16.0, run_copy,
                                 NULL);
    double scale = best_bandwidth(g_n, repeats, inner_repeats, 16.0, run_scale,
                                  NULL);
    double add = best_bandwidth(g_n, repeats, inner_repeats, 24.0, run_add,
                                NULL);
    double triad = best_bandwidth(g_n, repeats, inner_repeats, 24.0, run_triad,
                                  NULL);

    unsigned long long checksum = 0;
    for (size_t i = 0; i < g_n; i += 4099) {
        checksum ^= (unsigned long long)llround(g_a[i] * 1000.0);
    }

    printf("threads=%d array_gib_per=%.3f copy_gbs=%.3f scale_gbs=%.3f "
           "add_gbs=%.3f triad_gbs=%.3f checksum=%llu\n",
           omp_get_max_threads(), (double)bytes / 1073741824.0, copy, scale,
           add, triad, checksum);

    munmap(g_a, bytes);
    munmap(g_b, bytes);
    munmap(g_c, bytes);
    return 0;
}
