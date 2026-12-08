/* Same as beal_search.c but prints progress every ~5% of outer loop.
   Use for long runs (N>=1e18). Output format of final line identical. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <inttypes.h>

static uint64_t igcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}
static uint64_t iroot_u64(uint64_t n, int e) {
    if (n <= 1) return n;
    uint64_t lo = 1, hi = n;
    if (e >= 3) {
        int bits = (64 + e - 1) / e;
        if (bits < 63) { hi = 1ULL << bits; if (hi > n) hi = n; }
    }
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        __int128 p = 1; int overflow = 0;
        for (int i = 0; i < e; i++) { p *= mid; if (p > (__int128)n) { overflow = 1; break; } }
        if (overflow) hi = mid - 1; else lo = mid;
    }
    return lo;
}
static int cmp_u64(const void *a, const void *b) {
    uint64_t x = *(const uint64_t*)a, y = *(const uint64_t*)b;
    return (x > y) - (x < y);
}
static uint64_t *build_powers(uint64_t N, size_t *out_n) {
    size_t cap = 4096, n = 0;
    uint64_t *P = malloc(cap * sizeof(uint64_t));
    P[n++] = 1;
    for (int e = 3; ; e++) {
        uint64_t bmax = iroot_u64(N, e);
        if (bmax < 2) break;
        for (uint64_t b = 2; b <= bmax; b++) {
            __int128 p = 1;
            for (int i = 0; i < e; i++) p *= b;
            if ((uint64_t)p > N) break;
            if (n == cap) { cap *= 2; P = realloc(P, cap * sizeof(uint64_t)); }
            P[n++] = (uint64_t)p;
        }
        if (e >= 60) break;
        __int128 tw = 1; int ov = 0;
        for (int i = 0; i < e; i++) { tw *= 2; if (tw > (__int128)N) { ov = 1; break; } }
        if (ov) break;
    }
    qsort(P, n, sizeof(uint64_t), cmp_u64);
    size_t m = 0;
    for (size_t i = 0; i < n; i++) if (m == 0 || P[i] != P[m-1]) P[m++] = P[i];
    *out_n = m;
    return P;
}
typedef struct { uint64_t *tab; size_t mask; } HSet;
static HSet hset_create(size_t n) {
    size_t sz = 1; while (sz < n * 2) sz <<= 1;
    HSet h = { calloc(sz, sizeof(uint64_t)), sz - 1 };
    return h;
}
static void hset_insert(HSet *h, uint64_t x) {
    size_t i = (x * 11400714819323198485ull) & h->mask;
    while (h->tab[i]) { if (h->tab[i] == x) return; i = (i + 1) & h->mask; }
    h->tab[i] = x;
}
static int hset_has(HSet *h, uint64_t x) {
    size_t i = (x * 11400714819323198485ull) & h->mask;
    while (h->tab[i]) { if (h->tab[i] == x) return 1; i = (i + 1) & h->mask; }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s N\n", argv[0]); return 1; }
    uint64_t N = strtoull(argv[1], NULL, 10);
    clock_t t0 = clock();
    size_t nP; uint64_t *P = build_powers(N, &nP);
    fprintf(stderr, "built |P|=%zu in %.2fs\n", nP, (double)(clock()-t0)/CLOCKS_PER_SEC);
    HSet H = hset_create(nP + 1);
    for (size_t i = 0; i < nP; i++) hset_insert(&H, P[i]);
    uint64_t sols = 0, coprime = 0;
    size_t step = nP / 20; if (step == 0) step = 1;
    for (size_t i = 0; i < nP; i++) {
        if (i % step == 0) {
            fprintf(stderr, "progress %zu/%zu (%.0f%%) sols=%llu coprime=%llu elapsed=%.0fs\n",
                    i, nP, 100.0*i/nP, (unsigned long long)sols,
                    (unsigned long long)coprime, (double)(clock()-t0)/CLOCKS_PER_SEC);
            fflush(stderr);
        }
        uint64_t u = P[i];
        for (size_t j = i; j < nP; j++) {
            uint64_t v = P[j];
            if (v > N - u) break;
            uint64_t w = u + v;
            if (hset_has(&H, w)) {
                sols++;
                if (igcd(u, v) == 1) {
                    coprime++;
                    printf("COPRIME %llu + %llu = %llu\n",
                           (unsigned long long)u, (unsigned long long)v, (unsigned long long)w);
                    fflush(stdout);
                }
            }
        }
    }
    double sec = (double)(clock() - t0) / CLOCKS_PER_SEC;
    printf("N=%llu |P|=%zu sols=%llu coprime=%llu [%.2fs]\n",
           (unsigned long long)N, nP, (unsigned long long)sols,
           (unsigned long long)coprime, sec);
    free(P); free(H.tab);
    return 0;
}
