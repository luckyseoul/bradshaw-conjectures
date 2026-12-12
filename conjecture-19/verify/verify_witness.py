#!/usr/bin/env python3
"""Pure-Python check of the Conjecture 19 counterexample (no libraries).
D is computed by trial-division factorization; primality by trial division."""
def factor(n):
    f, d = {}, 2
    while d * d <= n:
        while n % d == 0:
            f[d] = f.get(d, 0) + 1; n //= d
        d += 1 if d == 2 else 2
    if n > 1: f[n] = f.get(n, 0) + 1
    return f
def D(n):  # arithmetic derivative: n * sum(e/p)
    return sum(n // p * e for p, e in factor(n).items())
def C(n):
    return (3 * n + 1) // 2 if n % 2 else n // 2
def isprime(m):
    return m > 1 and all(m % d for d in range(2, int(m ** 0.5) + 1))
n = 2243018819997
p, r, s, t = 19157, 4336523, 19081, 44082179
assert all(isprime(x) for x in (p, r, s, t))
assert n == 27 * p * r and C(n) == 4 * s * t
assert factor(n) == {3: 3, p: 1, r: 1} and factor(C(n)) == {2: 2, s: 1, t: 1}
Dn, DCn = D(n), D(C(n))
assert Dn == 27 * p * r + 27 * (p + r) == 2243136423357 and Dn % 2 == 1
assert DCn == 4 * s * t + 4 * (s + t) == 3364704635036
assert DCn == C(Dn)
assert n % 9 == 0  # not squarefree
print("n =", n, "=", factor(n))
print("C(n) =", C(n), "=", factor(C(n)))
print("D(n) =", Dn, " C(D(n)) =", C(Dn), " D(C(n)) =", DCn)
print("OK: D(C(n)) = C(D(n)) and 9 | n")
