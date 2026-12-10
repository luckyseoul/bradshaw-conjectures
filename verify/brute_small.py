import sys
N=int(sys.argv[1])
M=(3*N+1)//2+2
D=[0]*(M+1)
# sieve arithmetic derivative
spf=list(range(M+1))
i=2
while i*i<=M:
    if spf[i]==i:
        for j in range(i*i,M+1,i):
            if spf[j]==j: spf[j]=i
    i+=1
for n in range(2,M+1):
    p=spf[n]
    if p==n: D[n]=1
    else:
        m=n//p; D[n]=m+p*D[m]
C=lambda n:(3*n+1)//2 if n&1 else n//2
print([n for n in range(2,N+1) if D[C(n)]==C(D[n])])
