# Beal Conjecture — Challenge Notes

**Target:** Beal's conjecture (AMS Beal Prize, **$1,000,000**)
Statement: If A^x + B^y = C^z with integers A,B,C > 0 and exponents x,y,z ≥ 3,
then gcd(A,B,C) > 1.

**Prize rules:** https://www.ams.org/profession/prizes-awards/ams-supported/beal-prize-rules
Must publish a refereed solution and wait ≥ 2 years. We are NOT submitting;
we build computational evidence (extended verified search bound).

**Why this target (2026-12-07 triage):**
- Live $1M purse (unclaimed).
- Crypto-adjacent (modular filters, perfect powers, eventual elliptic/Mordell methods).
- Matches Jack strengths (number theory).
- Realistic 2-week deliverable = reproducible verified search bound, NOT the $1M itself.
- Erdős #1 (distinct subset sums, $500) is already **disproved (Lean)** — no prize.
- Erdős #64 (Erdős–Gyárfás, $1000, falsifiable) verified to n≤40 / cubic n≤48 (2026);
  finding a counterexample needs graphs of hundreds of vertices — poor solo odds.
- Certicom / BTC puzzles: ECDLP fit but infeasible solo without a pool.

**Published computational frontier (must beat or independently reproduce):**
- C^z ≤ 10^18: no coprime solutions (Jarosz/1kwas, isitsolved iis:2611.00198, 2026).
  Counts: N=1e15 → 599 sols / 0 coprime; 1e16 → 858; 1e17 → 1251; 1e18 → 1787.
- Independent Python check cited at N=1e9 (68) and N=1e11 (142).

**Honest feasibility:**
- Full solution / $1M: extremely unlikely in a sprint (would need proof or lucky CE).
- Realistic: independently reproduce published counts; push N as far as this box allows;
  archive every solution with gcd certificate. That is a real, verifiable contribution.
