# Beal Conjecture search

Independent computational search for counterexamples to the **Beal Conjecture**:

> If A^x + B^y = C^z with A, B, C > 0 and x, y, z ≥ 3, then A, B and C have a common prime factor.

Equivalently, we look for triples of values (u, v, w) where u, v and w are each perfect powers with
exponent ≥ 3 (1 = 1^k counts as a perfect power), u + v = w, and gcd(u, v) = 1. The
[AMS Beal Prize](https://www.ams.org/profession/prizes-awards/ams-supported/beal-prize-rules) is $1,000,000.

## Result

| Bound (w = C^z ≤ N) | \|P\| (perfect powers ≤ N) | solutions u+v=w | coprime solutions | time |
|---|---:|---:|---:|---|
| 10^9  | 1,260 | 68 | 0 | 0.01 s |
| 10^11 | 5,401 | 142 | 0 | 0.15 s |
| 10^15 | 106,776 | 599 | 0 | 103.55 s |
| 10^16 | 227,236 | 858 | 0 | 590.09 s (hash) / 50.27 s (two-pointer) |
| 10^17 | 484,737 | 1,251 | 0 | 3495.55 s |
| 10^18 (published frontier) | 1,036,002 | 1,787 | 0 | 1006.75 s (1 thread) / 137.05 s (8 threads) |
| **10^19 (this work)** | **2,217,529** | **2,605** | **0** | 901.26 s wall, 8 threads (`beal_par128`); earlier 64-bit run: 537.12 s, incomplete |
| **10^20 (this work)** | **4,752,349** | **3,818** | **0** | 3946.73 s wall, 8 threads (`beal_par128`, 128-bit) |

- **Validation against the published frontier.** The counts for 10^15, 10^16, 10^17 and 10^18 match
  the published search of Jarosz/1kwas (isitsolved iis:2611.00198, 2026) exactly.
- **Independent re-check of 10^19.** `verify_1e19.py` re-checks every row of `solutions_1e19.tsv`
  with exact integer roots: all rows satisfy u + v = w, each of u, v, w is a perfect power with
  exponent ≥ 3, all w ≤ 10^19, unique pairs, 0 bad rows, **0 coprime**, minimum gcd = 8.
  Output: `verify_1e19_output.txt`.
- The re-check validates the solutions that were *found*. Completeness of the 10^19 count rests on
  the algorithm and on the exact matches at 10^9 … 10^18. 2,605 is a new figure with no external
  reference to compare against yet.

- **10^20 (2026-12-08 IST).** `beal_par128` found |P| = 4,752,349, 3,818 solutions with w ≤ 10^20, **0 coprime**
  (3946.73 s). The independent re-check (`verify_bounded.py solutions_1e20.tsv 100000000000000000000`) gives
  3,818 rows, 3,818 unique, 0 bad, all w ≤ 10^20, 0 coprime, min gcd 8. All 2,605 solutions from 10^19 are
  contained in the 10^20 list. This is a search bound, **not a proof**, and nothing was submitted to the AMS.

Full log and certificates: [`RESULTS.md`](RESULTS.md). Approach notes: [`APPROACH.md`](APPROACH.md), [`NOTES.md`](NOTES.md).

> **Correction (2026-12-08 IST):** the 10^19 solution count is **2,605** (|P| = 2,217,529), not 2,603
> (2,217,528). The 64-bit searchers `beal_par`/`beal_twoptr` stop their exponent loop after exponent 60
> (`if (e >= 60) break;`), so they miss 2^61 = 2305843009213693952. The two missing solutions are
> 2^60 + 2^60 = 2^61 and 2^61 + 2^61 = 2^62, both with u = v, so gcd > 1: **coprime = 0 is unaffected.**
> The 128-bit searcher `beal_par128` finds them. Details in [`RESULTS.md`](RESULTS.md).

## Build and run

```bash
gcc -O3 -march=native -pthread -o beal_par beal_par.c
./beal_par 1000000000                                            # expect |P|=1260 sols=68 coprime=0
./beal_par 1000000000000000000                                   # expect |P|=1036002 sols=1787 coprime=0 (published frontier)
./beal_par 10000000000000000000 solutions_1e19.tsv progress.txt   # 64-bit beal_par MISSES 2^61: gives |P|=2217528 sols=2603
./beal_par128 10000000000000000000 sols128_1e19.tsv progress.txt   # correct: |P|=2217529 sols=2605 coprime=0
python3 verify_1e19.py solutions_1e19.tsv                        # independent re-check of the solution list
```

If a coprime hit is ever found, the searchers print `COPRIME u + v = w` immediately.

### Programs

| Source | Description | Integer range |
|---|---|---|
| `beal_par.c` | Parallel (pthreads, 8 threads) two-pointer searcher used for 10^19. Usage: `./beal_par N [solutions.tsv] [progress.txt]` | uint64 (N ≤ ~1.8·10^19) |
| `beal_par128.c` | 128-bit parallel two-pointer searcher (for bounds above 10^19). Usage: `./beal_par128 N [solutions.tsv] [progress.txt]` | unsigned __int128 |
| `beal_twoptr.c` | Single-thread two-pointer searcher (~12× faster than the hash-set version) | uint64 |
| `beal_search.c`, `beal_search_progress.c` | Original hash-set searchers | uint64 |
| `powers.py`, `search.py` | Python helpers / slower Python cross-check (small N) | Python int |
| `verify_1e19.py` | Pure-Python exact re-check of a solutions TSV | Python int |

### Data files

| File | Contents |
|---|---|
| `solutions_1e19.tsv` | 2,603 solutions (incomplete: misses the 2 with 2^61, see `sols128_1e19.tsv`) with w ≤ 10^19: u, v, w, power forms, gcd(u, v) |
| `sols_1e18_gate.tsv` | 1,787 solutions at 10^18 (parallel validation gate) |
| `sols_1000000000.tsv`, `sols_1000000000000000.tsv`, `sols_10000000000000000.tsv` | Solution lists at 10^9, 10^15, 10^16 |
| `solutions_1e9.json`, `solutions_1e11.json` | Solution lists at 10^9 and 10^11 (JSON) |
| `results_*.txt` | Raw output lines and progress logs of each run |

## NOT claimed

- **No counterexample to the Beal Conjecture was found.** Finding none up to 10^19 is a search bound,
  not a proof of the conjecture.
- **Nothing has been submitted to the AMS**, and the $1M prize is not claimed or implied.
- The 10^19 bound has not been peer reviewed or independently reproduced by anyone else yet.
