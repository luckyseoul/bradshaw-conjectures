#!/usr/bin/env python3
"""Standard-library check of the two failures of Bradshaw's Conjecture 20:
D(C_{a,b}(n)) = C_{a,b}(D(n)) with n not squarefree, where C_{a,b}(n) = (an+b)/2 for odd n, n/2 for even n.
  (a,b,n) = (17,7,125):            the first counterexample, from the Omega Institute's Lean certificate
  (a,b,n) = (3,1,2243018819997):   Bradshaw's original map; the least counterexample for this pair
                                   (see conjecture-19/ for the minimality scan)
"""
def factor(n):
    f, d = {}, 2
    while d * d <= n:
        while n % d == 0:
            f[d] = f.get(d, 0) + 1; n //= d
        d += 1 if d == 2 else 2
    if n > 1: f[n] = f.get(n, 0) + 1
    return f
def D(n):
    return sum(n // p * e for p, e in factor(n).items())
def Cab(a, b, n):
    return (a * n + b) // 2 if n % 2 else n // 2
for a, b, n in [(17, 7, 125), (3, 1, 2243018819997)]:
    assert (a - b) % 2 == 0
    f = factor(n); lhs = D(Cab(a, b, n)); rhs = Cab(a, b, D(n))
    assert lhs == rhs and max(f.values()) >= 2
    print(f"(a,b)=({a},{b}) n={n}={f}: C(n)={Cab(a,b,n)}={factor(Cab(a,b,n))}, D(C(n))=C(D(n))={lhs}, not squarefree")
print("OK")
