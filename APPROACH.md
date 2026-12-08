# Approach

## Algorithm (value-bounded perfect-power search)
1. Build the sorted set P of all perfect powers b^e ≤ N with e ≥ 3 (include 1 = 1^e).
2. For each pair (u,v) with u ≤ v, u+v ≤ N, check whether w = u+v is in P (binary search / set).
3. Each hit (u,v,w) is a Beal equation in *values*. Bases share prime factors with their powers,
   so a counterexample is exactly a hit with gcd(u,v)=1 (equivalently gcd of the three values = 1).
4. Record every solution and flag those with gcd=1.

This matches the Jarosz/1kwas method (iis:2611.00198 §3). We first reproduce their small-N
counts as a tooling certificate, then push N.

## Implementation plan
- `powers.py` / `search.py`: Python baseline (gmpy2), exact, slow — for N ≤ ~1e12 validation.
- `beal_search.c`: C64/__int128 for speed, target N ≥ 1e15.
- Every claimed bound must be reproducible from the code on disk; never fabricate counts.

## What counts as progress
- Matching published solution counts at 1e9, 1e11, 1e15.
- A new verified N > published frontier, OR a clean independent reproduction with full solution list.
