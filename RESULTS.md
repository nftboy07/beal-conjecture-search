# Beal Search Results

Timezone: Asia/Calcutta (IST). All runs on this Linux box, reproducible via `./beal_search N`.

## Tooling certificate (independent reproduction of published counts)

Source of published numbers: Jarosz/1kwas, isitsolved iis:2611.00198 §3 (2026).

| N | \|P\| (ours) | sols (ours) | coprime | time (C) | published \|P\| / sols | match |
|---|-------------|-------------|---------|----------|------------------------|-------|
| 10^9  | 1260    | 68    | 0 | 0.01s    | — / 68     | YES |
| 10^11 | 5401    | 142   | 0 | 0.15s    | — / 142    | YES |
| 10^15 | 106776  | 599   | 0 | 103.55s  | 106776 / 599  | YES |
| 10^16 | 227236  | 858   | 0 | 590.09s  | 227236 / 858  | YES |
| 10^17 | 484737  | 1251  | 0 | 3495.55s | 484737 / 1251 | YES |
| 10^18 | (running / pending) | | | | 1036002 / 1787 | — |

**Computed (not a mathematical proof of Beal):** independently verified on this box —
no Beal counterexample (coprime perfect-power triple) with C^z ≤ 10^17.
Published frontier is 10^18; 10^18 reproduction is in progress.

### Run log (Asia/Calcutta)
- 10^17 finished Tue Dec 8 ~00:39 IST 2026 — `results_1e17.txt`
- Exact line: `N=100000000000000000 |P|=484737 sols=1251 coprime=0 [3495.55s]`

## How to reproduce
```
cd /workspace/math-challenge/beal
gcc -O3 -march=native -o beal_search beal_search.c -lm
./beal_search 1000000000                 # expect sols=68  coprime=0
./beal_search 1000000000000000           # expect sols=599 coprime=0
./beal_search 100000000000000000         # expect sols=1251 coprime=0
./beal_search 1000000000000000000        # expect sols=1787 coprime=0 (frontier)
```
Python cross-check (slower, N≤1e11): `source ../venv/bin/activate && python search.py 1000000000`
Full solution list at N=1e9 (68 entries, all gcd>1): `solutions_1e9.json`

## Coprime certificate
For every hit (u,v,w) with u,v,w ∈ P and u+v=w, we compute gcd(u,v) via Euclidean algorithm
(uint64). A counterexample requires gcd(u,v)=1. Across all runs to date, that count is 0.
(If a coprime hit ever appears, the binary prints `COPRIME u + v = w` immediately.)

## Runtime scaling (measured → predicted)
| step | \|P\| ratio | pair-work ratio | measured/predicted time |
|------|------------|-----------------|-------------------------|
| 1e16 → 1e17 | 2.13× | ~4.55× | 590s → 3496s (5.9×; cache effects) |
| 1e17 → 1e18 | ~2.14× | ~4.57× | predict ~4–5 h |

## What is NOT claimed
- We have not found a counterexample.
- We have not proved Beal's conjecture.
- Matching published counts is an independent reproduction, not a new bound (until N > 10^18).
- We have not submitted anything to AMS.
Tue Dec  8 00:40:06 IST 2026

## Algorithm note (Asia/Calcutta Dec 8 ~00:44 IST)
Switched from hash-set searcher to two-pointer/`beal_twoptr` after measuring ~12× speedup
at N=10^16 (50.27s vs 590.09s), same counts. Hash 10^18 run was stopped at ~2.5 min and
restarted with twoptr (predicted ~15–20 min). Final line format unchanged.
=== 1e18 finished Tue Dec  8 00:44:22 IST 2026 ===


## 10^18 — FRONTIER REPRODUCED (Asia/Calcutta Dec 8 2026 ~03:06 IST)
| N | |P| | sols | coprime | time | published | match |
|---|-----|------|---------|------|-----------|-------|
| 10^18 | 1036002 | 1787 | 0 | 1006.75s (beal_twoptr) | 1787 | YES |

**Computed (independently verified on this box):** no Beal counterexample with C^z <= 10^18.
This matches the published frontier (Jarosz/1kwas, iis:2611.00198) exactly.
Reproduce: `./beal_twoptr 1000000000000000000`  -> sols=1787 coprime=0

Next frontier: 10^19 would be NOVEL (beyond published). uint64 holds w=u+v<=1e19 (<1.8e19), so
no __int128 needed for N=1e19. Estimated ~75 min single-core; box suspends when idle, so the run
only progresses during active sessions. Parallelizing across 8 cores would cut this ~6-8x.

## 10^19 (beyond published frontier) — run 2026-12-08, Asia/Calcutta

Search: all triples u+v=w with u,v,w in P (perfect powers, exponent >= 3, plus 1), w <= 10^19, counting those with gcd(u,v)=1.

| N | \|P\| | sols | coprime | wall time |
|---|---|---|---|---|
| 10^19 | ~~2217528~~ → 2217529 | ~~2603~~ → 2605 | 0 | 537.12 s (8 threads, 64-bit, incomplete) / 901.26 s (beal_par128, corrected) |

- Method: `beal_par.c` (pthreads, 8 threads, dynamic chunks of 16 outer indices; per-thread binary search for start pointer, then two-pointer scan; overflow guarded by `v > N-u` check before `u+v`; powers built with __int128). Build: `gcc -O3 -march=native -pthread -o beal_par beal_par.c`. Run: `./beal_par 10000000000000000000 solutions_1e19.tsv results_1e19_progress.txt`.
- Validation gate (beal_par vs. verified table, exact match required): 10^9 -> 1260/68/0 OK; 10^15 -> 106776/599/0 OK; 10^16 -> 227236/858/0 OK; 10^18 -> 1036002/1787/0 OK (137.05 s wall vs 1006.75 s single-thread). Also all 1787 solutions at 10^18 are a subset of the 2603 at 10^19.
- Independent re-check (`verify_1e19.py`, pure-Python exact integer roots; gmpy2 not installed on box): all 2603 rows satisfy u+v==w, u,v,w each perfect power with exponent >= 3, all w <= 10^19, 2603 unique pairs, 0 failures, 0 coprime, min gcd = 8. Output: `verify_1e19_output.txt`.
- Files: `results_1e19.txt`, `solutions_1e19.tsv` (u,v,w, base^exp forms, gcd), `results_1e19_progress.txt`, `verify_1e19_output.txt`, `beal_par.c`, `beal_par`.
- Note: the independent re-check validates the *found* solutions; completeness of the search rests on the algorithm and on the exact count matches at 10^9..10^18 against the earlier searchers and the published 10^18 frontier. 10^19 count (2603) is a new figure with no external reference to compare with.

### What is NOT claimed (10^19)
- No Beal counterexample was found with C^z <= 10^19. That is a search bound, not a proof of the conjecture.
- Nothing has been submitted to the AMS, and the $1M prize is not claimed or implied. The 10^19 bound has not been peer reviewed or independently reproduced by anyone else.

### CORRECTION 2026-12-08 10:40 IST: 10^19 solution count is 2605, not 2603
- The 128-bit searcher `beal_par128` re-ran 10^19 and found |P|=2217529, sols=2605, coprime=0 (901.26 s wall). File: `sols128_1e19.tsv`.
- The two extra solutions are 2^60 + 2^60 = 2^61 and 2^61 + 2^61 = 2^62. The extra power is 2^61 = 2305843009213693952.
- Cause: in `beal_par.c` / `beal_twoptr.c` (build_powers) the exponent loop has `if (e >= 60) break;` after exponent 60. So exponent 61 is never tried, and 2^61 is missed. 61 is prime, so no lower exponent produces it. (2^62 = 4^31 and 2^63 = 8^21 are generated via lower exponents, which is why |P| is short by only 1.)
- Effect on coprime: none. Both extra solutions have u = v, so gcd = u = 2^60 / 2^61 > 1. `verify_1e19.py` on `sols128_1e19.tsv`: 2605 rows, 2605 unique, 0 bad, 0 coprime, min gcd 8 (`verify_1e19_output_128.txt`). "coprime = 0 for C^z <= 10^19" stands.
- Corrected: 10^19 |P| = 2217529, sols = 2605, coprime = 0. The 10^18 counts (1036002 / 1787 / 0) are unaffected, because 2^61 > 10^18; `beal_par128` at 10^18 gives 1036002 / 1787 / 0.

## 10^20 (further extension beyond published 10^18 frontier and our 10^19) — run 2026-12-08 IST

| N | \|P\| | sols | coprime | wall time |
|---|---|---|---|---|
| 10^20 | 4752349 | 3818 | 0 | 3946.73 s (8 threads, `beal_par128`, unsigned __int128) |

Program output (`results_1e20.txt`): `N=100000000000000000000 |P|=4752349 sols=3818 coprime=0 [3946.73s wall, 8 threads]`
- Method: `beal_par128.c`, pthreads, 8 threads, dynamic chunks of 16 outer indices, two-pointer scan, all values `unsigned __int128`, overflow guarded by `v > N-u` before adding, exponent loop to e < 127 (so no missed high exponents like the 64-bit 2^61 bug).
- Validation of beal_par128 before 10^20: 10^9 -> 1260/68/0; 10^18 -> 1036002/1787/0; 10^19 -> 2217529/2605/0 (the corrected count; see the correction note above).
- Consistency: all 2605 solutions of 10^19 (`sols128_1e19.tsv`) appear in `solutions_1e20.tsv` (0 missing).
- Independent re-check (`verify_bounded.py solutions_1e20.tsv 100000000000000000000`, pure-Python exact integer roots): 3818 rows, 3818 unique, 0 bad (each row: u+v==w and u,v,w perfect powers with exponent >= 3), all w <= 10^20, 0 coprime, min gcd 8. Output: `verify_1e20_output.txt`.
- Files: `results_1e20.txt`, `results_1e20_progress.txt`, `solutions_1e20.tsv`, `verify_bounded.py`, `verify_1e20_output.txt`, `beal_par128.c`, `beal_par128`.

### What is NOT claimed (10^20)
- No Beal counterexample was found with C^z <= 10^20. This is a computational search bound, not a proof.
- Nothing has been submitted to the AMS and the $1M prize is not claimed or implied. The bound is not peer reviewed or independently reproduced by anyone else. The re-check validates the found solutions; completeness rests on the algorithm and the gate matches at smaller bounds.
