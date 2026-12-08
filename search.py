"""
Beal value-search: find all u+v=w with u,v,w perfect powers (exp>=3), u<=v, w<=N.
Report solutions and count those with gcd(u,v)==1 (would be Beal counterexamples).
"""
import math, time, sys
from gmpy2 import mpz, gcd
from powers import perfect_powers

def search(N: int, list_solutions: bool = False):
    t0 = time.time()
    P = perfect_powers(N)
    Pset = set(P)
    nP = len(P)
    sols = 0
    coprime = 0
    solution_list = []
    # two-pointer / nested: for each u, for each v>=u with u+v<=N, check membership
    for i, u in enumerate(P):
        # binary-search style upper on v
        for j in range(i, nP):
            v = P[j]
            w = u + v
            if w > N:
                break
            if w in Pset:
                sols += 1
                g = gcd(u, v)
                if g == 1:
                    coprime += 1
                if list_solutions:
                    solution_list.append((int(u), int(v), int(w), int(g)))
    elapsed = time.time() - t0
    return {
        "N": N, "nP": nP, "solutions": sols, "coprime": coprime,
        "seconds": elapsed, "solutions_list": solution_list if list_solutions else None,
    }

if __name__ == "__main__":
    Ns = [int(x) for x in sys.argv[1:]] or [10**6, 10**7, 10**8, 10**9]
    for N in Ns:
        r = search(N, list_solutions=(N <= 10**9))
        print(f"N={N:<12} |P|={r['nP']:<8} sols={r['solutions']:<6} coprime={r['coprime']}  [{r['seconds']:.2f}s]", flush=True)
        if r["solutions_list"] is not None and N <= 10**7:
            for u,v,w,g in r["solutions_list"][:20]:
                print(f"  {u}+{v}={w}  gcd={g}")
