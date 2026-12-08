"""Enumerate perfect powers b^e <= N with e >= 3."""
import math
from gmpy2 import mpz, iroot, is_power

def perfect_powers(N: int):
    """Return sorted unique list of b^e <= N, e>=3 (includes 1)."""
    N = mpz(N)
    S = {mpz(1)}
    # cubes and higher: for each exponent e>=3, b from 2 .. floor(N^(1/e))
    e = 3
    while True:
        # max base with b^e <= N
        bmax, exact = iroot(N, e)
        if bmax < 2:
            break
        for b in range(2, int(bmax) + 1):
            S.add(mpz(b) ** e)
        e += 1
        # safety: once 2^e > N, stop
        if (mpz(2) ** e) > N:
            break
    return sorted(S)
