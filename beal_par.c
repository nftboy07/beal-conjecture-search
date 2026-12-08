/* Two-pointer membership: sequential scan, better cache than hash for large |P|. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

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


#define NT 8
#define CHUNK 16
typedef struct { uint64_t u,v,w; } Sol;
typedef struct { Sol *s; size_t n, cap; uint64_t coprime; } TL;
static uint64_t *P; static size_t nP; static uint64_t N;
static volatile size_t next_i = 0;
static volatile size_t done_i = 0;
static TL tl[NT];

static void *worker(void *arg) {
    TL *t = (TL*)arg;
    for (;;) {
        size_t i0 = __sync_fetch_and_add(&next_i, CHUNK);
        if (i0 >= nP) break;
        size_t i1 = i0 + CHUNK; if (i1 > nP) i1 = nP;
        for (size_t i = i0; i < i1; i++) {
            uint64_t u = P[i];
            size_t lo = i, hi = nP;
            while (lo < hi) { size_t m = (lo+hi)/2; if (P[m] < 2*u) lo = m+1; else hi = m; }
            size_t k = lo;
            for (size_t j = i; j < nP; j++) {
                uint64_t v = P[j];
                if (v > N - u) break;
                uint64_t w = u + v;
                while (k < nP && P[k] < w) k++;
                if (k < nP && P[k] == w) {
                    if (t->n == t->cap) { t->cap = t->cap ? t->cap*2 : 1024; t->s = realloc(t->s, t->cap*sizeof(Sol)); }
                    t->s[t->n++] = (Sol){u,v,w};
                    if (igcd(u,v) == 1) { t->coprime++;
                        printf("COPRIME %llu + %llu = %llu\n",(unsigned long long)u,(unsigned long long)v,(unsigned long long)w); fflush(stdout); }
                }
            }
        }
        __sync_fetch_and_add(&done_i, i1 - i0);
    }
    return NULL;
}
static int cmp_sol(const void *a, const void *b) {
    const Sol *x=a,*y=b;
    if (x->w!=y->w) return x->w<y->w?-1:1;
    if (x->u!=y->u) return x->u<y->u?-1:1;
    return 0;
}
static void forms(FILE *f, uint64_t v) {
    int first = 1;
    for (int e = 3; e < 64; e++) {
        uint64_t b = iroot_u64(v, e);
        if (b < 2) break;
        __int128 p = 1; for (int i=0;i<e;i++) p *= b;
        if (p == (__int128)v) { fprintf(f, "%s%llu^%d", first?"":"|", (unsigned long long)b, e); first = 0; }
    }
    if (first) fprintf(f, "1");
}
int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s N [solutions.tsv] [progress.txt]\n", argv[0]); return 1; }
    N = strtoull(argv[1], NULL, 10);
    const char *solf = argc > 2 ? argv[2] : NULL;
    const char *progf = argc > 3 ? argv[3] : NULL;
    struct timespec a,b; clock_gettime(CLOCK_MONOTONIC,&a);
    P = build_powers(N, &nP);
    pthread_t th[NT];
    for (int i = 0; i < NT; i++) pthread_create(&th[i], NULL, worker, &tl[i]);
    for (;;) {
        sleep(1); static int tick=0; if (++tick % 30 && done_i < nP) continue;
        clock_gettime(CLOCK_MONOTONIC,&b);
        double el = (b.tv_sec-a.tv_sec)+(b.tv_nsec-a.tv_nsec)/1e9;
        size_t d = done_i; uint64_t sols = 0;
        for (int i=0;i<NT;i++) sols += tl[i].n;  /* approximate while running */
        if (progf) { FILE *pf = fopen(progf,"a"); if (pf) { fprintf(pf,"done_i=%zu/%zu (%.1f%%) sols_so_far~%llu elapsed=%.0fs\n", d,nP,100.0*d/nP,(unsigned long long)sols,el); fclose(pf);} }
        if (d >= nP) break;
    }
    for (int i = 0; i < NT; i++) pthread_join(th[i], NULL);
    clock_gettime(CLOCK_MONOTONIC,&b);
    double el = (b.tv_sec-a.tv_sec)+(b.tv_nsec-a.tv_nsec)/1e9;
    size_t tot = 0; uint64_t cop = 0;
    for (int i=0;i<NT;i++){ tot += tl[i].n; cop += tl[i].coprime; }
    Sol *all = malloc((tot?tot:1)*sizeof(Sol)); size_t m = 0;
    for (int i=0;i<NT;i++){ memcpy(all+m, tl[i].s, tl[i].n*sizeof(Sol)); m += tl[i].n; }
    qsort(all, tot, sizeof(Sol), cmp_sol);
    if (solf) {
        FILE *f = fopen(solf,"w");
        fprintf(f,"u\tv\tw\tu_forms\tv_forms\tw_forms\tgcd\n");
        for (size_t i=0;i<tot;i++){
            fprintf(f,"%llu\t%llu\t%llu\t",(unsigned long long)all[i].u,(unsigned long long)all[i].v,(unsigned long long)all[i].w);
            forms(f,all[i].u); fputc('\t',f); forms(f,all[i].v); fputc('\t',f); forms(f,all[i].w);
            fprintf(f,"\t%llu\n",(unsigned long long)igcd(all[i].u,all[i].v));
        }
        fclose(f);
    }
    printf("N=%llu |P|=%zu sols=%zu coprime=%llu [%.2fs wall, %d threads]\n",
           (unsigned long long)N, nP, tot, (unsigned long long)cop, el, NT);
    return 0;
}
