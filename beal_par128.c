/* 128-bit Beal searcher: 8 threads, two-pointer. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>
typedef unsigned __int128 u128;
static void pr(FILE *f, u128 x) { char b[64]; int n=0; if(!x){fputc('0',f);return;} while(x){b[n++]='0'+(int)(x%10); x/=10;} while(n) fputc(b[--n],f); }
static u128 parse(const char *s){ u128 x=0; for(;*s;s++) x=x*10+(*s-'0'); return x; }
static u128 igcd(u128 a, u128 b) { while (b) { u128 t = a % b; a = b; b = t; } return a; }
static u128 iroot(u128 n, int e) {
    if (n <= 1) return n;
    u128 lo = 1, hi = (u128)1 << ((128 + e - 1) / e); if (hi > n) hi = n;
    while (lo < hi) {
        u128 mid = lo + (hi - lo + 1) / 2;
        u128 p = 1; int ov = 0;
        for (int i = 0; i < e; i++) { p *= mid; if (p > n) { ov = 1; break; } }
        if (ov) hi = mid - 1; else lo = mid;
    }
    return lo;
}
static int cmp(const void *a, const void *b) { u128 x=*(const u128*)a, y=*(const u128*)b; return (x>y)-(x<y); }
static u128 *build(u128 N, size_t *out) {
    size_t cap = 4096, n = 0; u128 *P = malloc(cap*sizeof(u128)); P[n++] = 1;
    for (int e = 3; e < 127; e++) {
        u128 bmax = iroot(N, e); if (bmax < 2) break;
        for (u128 b = 2; b <= bmax; b++) {
            u128 p = 1; for (int i = 0; i < e; i++) p *= b;   /* b<=bmax => p<=N, no overflow */
            if (n == cap) { cap *= 2; P = realloc(P, cap*sizeof(u128)); }
            P[n++] = p;
        }
    }
    qsort(P, n, sizeof(u128), cmp);
    size_t m = 0; for (size_t i = 0; i < n; i++) if (m == 0 || P[i] != P[m-1]) P[m++] = P[i];
    *out = m; return P;
}
#define NT 8
#define CHUNK 16
typedef struct { u128 u,v,w; } Sol;
typedef struct { Sol *s; size_t n, cap; uint64_t coprime; } TL;
static u128 *P; static size_t nP; static u128 N;
static volatile size_t next_i = 0, done_i = 0;
static TL tl[NT];
static void *worker(void *arg) {
    TL *t = (TL*)arg;
    for (;;) {
        size_t i0 = __sync_fetch_and_add(&next_i, CHUNK);
        if (i0 >= nP) break;
        size_t i1 = i0 + CHUNK; if (i1 > nP) i1 = nP;
        for (size_t i = i0; i < i1; i++) {
            u128 u = P[i];
            size_t lo = i, hi = nP;
            while (lo < hi) { size_t m = (lo+hi)/2; if (P[m] < 2*u) lo = m+1; else hi = m; }
            size_t k = lo;
            for (size_t j = i; j < nP; j++) {
                u128 v = P[j];
                if (v > N - u) break;
                u128 w = u + v;
                while (k < nP && P[k] < w) k++;
                if (k < nP && P[k] == w) {
                    if (t->n == t->cap) { t->cap = t->cap ? t->cap*2 : 1024; t->s = realloc(t->s, t->cap*sizeof(Sol)); }
                    t->s[t->n++] = (Sol){u,v,w};
                    if (igcd(u,v) == 1) { t->coprime++; printf("COPRIME "); pr(stdout,u); printf(" + "); pr(stdout,v); printf(" = "); pr(stdout,w); printf("\n"); fflush(stdout); }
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
static void forms(FILE *f, u128 v) {
    int first = 1;
    for (int e = 3; e < 127; e++) {
        u128 b = iroot(v, e); if (b < 2) break;
        u128 p = 1; for (int i=0;i<e;i++) p *= b;
        if (p == v) { if(!first) fputc('|',f); pr(f,b); fprintf(f,"^%d",e); first = 0; }
    }
    if (first) fprintf(f, "1");
}
int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s N [solutions.tsv] [progress.txt]\n", argv[0]); return 1; }
    N = parse(argv[1]);
    const char *solf = argc > 2 ? argv[2] : NULL, *progf = argc > 3 ? argv[3] : NULL;
    struct timespec a,b; clock_gettime(CLOCK_MONOTONIC,&a);
    P = build(N, &nP);
    pthread_t th[NT];
    for (int i = 0; i < NT; i++) pthread_create(&th[i], NULL, worker, &tl[i]);
    int tick = 0;
    for (;;) {
        sleep(1);
        if (++tick % 30 && done_i < nP) continue;
        clock_gettime(CLOCK_MONOTONIC,&b);
        double el = (b.tv_sec-a.tv_sec)+(b.tv_nsec-a.tv_nsec)/1e9;
        size_t d = done_i, sols = 0; for (int i=0;i<NT;i++) sols += tl[i].n;
        if (progf) { FILE *pf = fopen(progf,"a"); if (pf) { fprintf(pf,"done_i=%zu/%zu (%.1f%%) sols_so_far~%zu elapsed=%.0fs\n", d,nP,100.0*d/nP,sols,el); fclose(pf);} }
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
            pr(f,all[i].u); fputc('\t',f); pr(f,all[i].v); fputc('\t',f); pr(f,all[i].w); fputc('\t',f);
            forms(f,all[i].u); fputc('\t',f); forms(f,all[i].v); fputc('\t',f); forms(f,all[i].w);
            fputc('\t',f); pr(f,igcd(all[i].u,all[i].v)); fputc('\n',f);
        }
        fclose(f);
    }
    printf("N="); pr(stdout,N); printf(" |P|=%zu sols=%zu coprime=%llu [%.2fs wall, %d threads]\n", nP, tot, (unsigned long long)cop, el, NT);
    return 0;
}
