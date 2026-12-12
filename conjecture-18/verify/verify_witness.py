# Independent check of every number in the note (pure Python, no libraries).
import sys
def factor(n):
    f=[];d=2
    while d*d<=n:
        while n%d==0: f.append(d); n//=d
        d+=1 if d==2 else 2
    if n>1: f.append(n)
    return f
def D(n):
    if n<=1: return 0
    s=0
    for p in set(factor(n)):
        k=0;m=n
        while m%p==0: m//=p;k+=1
        s+=k*n//p
    return s
def C(n): return (3*n+1)//2 if n%2 else n//2
n=14742475879
print("n factors", factor(n))
cn=C(n); print("C(n)",cn,factor(cn))
dn=D(n); print("D(n)",dn, [401*457,401*80447,457*80447])
print("D(C(n))",D(cn),[233*2671,233*35533,2671*35533])
print("C(D(n))",C(dn))
print("n mod 3",n%3, "D(n) odd", dn%2)
for p in [401,457,80447,233,2671,35533]: print(p, factor(p)==[p], int(p**0.5))
# Bradshaw's 30 + 5 + n : classify
sols=[int(x) for x in open(sys.argv[1] if len(sys.argv)>1 else 'search/solutions.txt').read().split()]
print(len(sols))
for s in sols:
    f=factor(s); ok=D(C(s))==C(D(s))
    print(s, f, len(f), s%3, ok)
print("--- compatibility check for semiprime solutions")
for s in sols:
    f=factor(s)
    if len(f)!=2: continue
    p,q=f; g=factor(C(s))
    print(s, p,q, g, len(g)==2 and sum(g)==(p+q)//2 and g[0]*g[1]==(3*s+1)//2)
