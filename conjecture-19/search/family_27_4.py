#!/usr/bin/env python3
"""Search the family n = 27*p*r, C(n) = 4*s*t (p, r, s, t odd primes, D(n) odd).

Since D(27)/27 = D(4)/4 = 1, the terms of size n cancel in 2*D(C(n)) = 3*D(n) + 1,
leaving 8st = 81pr + 1 and 8(s+t) = 81(p+r). Eliminating t gives
    81 (p - s)(r - s) = 73 s^2 - 1,   t = 81 (p + r)/8 - s.
For every prime s <= S and every factor pair of (73 s^2 - 1)/81, with both signs,
this prints n p r s t sign ok, where ok checks D(C(n)) = C(D(n)) directly.
Standard library only.  Usage: python3 family_27_4.py 300000
"""
import sys, math, random

def is_prime(n):
    if n < 2:
        return False
    small = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41)
    for p in small:
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2; s += 1
    for a in small:  # deterministic for n < 3.3e24
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True

def rho(n):
    if n % 2 == 0:
        return 2
    rng = random.Random(n)
    while True:
        c = rng.randrange(1, n); y = rng.randrange(0, n); g = r = q = 1
        m = 128
        while g == 1:
            x = y
            for _ in range(r):
                y = (y * y + c) % n
            k = 0
            while k < r and g == 1:
                ys = y
                for _ in range(min(m, r - k)):
                    y = (y * y + c) % n
                    q = q * abs(x - y) % n
                g = math.gcd(q, n); k += m
            r *= 2
        if g == n:
            g = 1
            while g == 1:
                ys = (ys * ys + c) % n
                g = math.gcd(abs(x - ys), n)
        if g != n:
            return g

def factor(n, f=None):
    f = {} if f is None else f
    for p in (2, 3, 5, 7, 11, 13):
        while n % p == 0:
            f[p] = f.get(p, 0) + 1; n //= p
    stack = [n] if n > 1 else []
    while stack:
        m = stack.pop()
        if is_prime(m):
            f[m] = f.get(m, 0) + 1
        else:
            d = rho(m); stack += [d, m // d]
    return f

def divisors(n):
    ds = [1]
    for p, e in factor(n).items():
        ds = [d * p**k for d in ds for k in range(e + 1)]
    return sorted(ds)

def D(n):
    return sum(n // p * e for p, e in factor(n).items())

def C(n):
    return (3 * n + 1) // 2 if n % 2 else n // 2

S = int(sys.argv[1]) if len(sys.argv) > 1 else 300000
sieve = bytearray([1]) * (S + 1); sieve[0:2] = b"\0\0"
for i in range(2, int(S**0.5) + 1):
    if sieve[i]:
        sieve[i*i::i] = bytearray(len(sieve[i*i::i]))
res = set()
for s in range(3, S + 1):
    if not sieve[s] or (73 * s * s - 1) % 81:
        continue
    N = (73 * s * s - 1) // 81
    for a in divisors(N):
        b = N // a
        if a > b:
            break
        for sg in (1, -1):
            p, r = s + sg * a, s + sg * b
            if p < 3 or r < 3 or not is_prime(p) or not is_prime(r):
                continue
            if (81 * (p + r)) % 8:
                continue
            t = 81 * (p + r) // 8 - s
            if t < 3 or not is_prime(t):
                continue
            n = 27 * p * r
            res.add((n, p, r, s, t, sg, D(C(n)) == C(D(n))))
for x in sorted(res):
    print(*x)
