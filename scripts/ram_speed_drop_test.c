#define _GNU_SOURCE

#include <math.h>
#include <omp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

static size_t g_n;
static double *g_a;
static double *g_b;
static double *g_c;
static const double g_scalar = 3.0;
static const char *g_stop_path = "/tmp/ram_speed_drop.stop";

static void copy_kernel(void) {
#pragma omp parallel for schedule(static)
    for (size_t i = 0; i < g_n; ++i) {
        g_c[i] = g_a[i];
    }
}

static void triad_kernel(void) {
#pragma omp parallel for schedule(static)
    for (size_t i = 0; i < g_n; ++i) {
        g_a[i] = g_b[i] + g_scalar * g_c[i];
    }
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

static double monotonic_seconds(void) {
    struct timespec value;
    clock_gettime(CLOCK_MONOTONIC, &value);
    return (double)value.tv_sec + (double)value.tv_nsec / 1.0e9;
}

int main(int argc, char **argv) {
    double duration = argc > 1 ? atof(argv[1]) : 300.0;
    g_n = env_size("BENCH_ELEMENTS", 268435456ULL);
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
    copy_kernel();
    triad_kernel();

    double start = omp_get_wtime();
    double bucket_start = start;
    uint64_t copy_bytes = 0;
    uint64_t triad_bytes = 0;
    printf("START threads=%d duration=%.1f array_gib=%.3f\n",
           omp_get_max_threads(), duration,
           (double)bytes / 1073741824.0);
    fflush(stdout);

    while (omp_get_wtime() - start < duration &&
           access(g_stop_path, F_OK) != 0) {
        copy_kernel();
        copy_bytes += (uint64_t)g_n * 16ULL;
        triad_kernel();
        triad_bytes += (uint64_t)g_n * 24ULL;
        double now = omp_get_wtime();
        if (now - bucket_start >= 1.0) {
            double elapsed = now - bucket_start;
            double total_elapsed = now - start;
            printf("SPEED elapsed=%.3f copy_gbs=%.3f triad_gbs=%.3f "
                   "total_gbs=%.3f monotonic_s=%.6f\n",
                   total_elapsed,
                   (double)copy_bytes / elapsed / 1.0e9,
                   (double)triad_bytes / elapsed / 1.0e9,
                   (double)(copy_bytes + triad_bytes) / elapsed / 1.0e9,
                   monotonic_seconds());
            fflush(stdout);
            bucket_start = now;
            copy_bytes = 0;
            triad_bytes = 0;
        }
    }

    unsigned long long checksum = 0;
    for (size_t i = 0; i < g_n; i += 4099) {
        checksum ^= (unsigned long long)llround(g_a[i] * 1000.0);
    }
    printf("END checksum=%llu\n", checksum);
    return 0;
}
