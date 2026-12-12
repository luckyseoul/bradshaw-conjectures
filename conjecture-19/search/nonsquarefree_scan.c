/* Exhaustive check of every odd non-squarefree n <= N for D(C(n)) = C(D(n)).
 * D is the arithmetic derivative, C(n) = (3n+1)/2 for odd n and n/2 for even n.
 * Write n = q^2 k with q an odd prime and k odd, so D(n) = 2qk + q^2 D(k).
 *  - q <= Q0: sieve D(k) over k = 1, 3, 5, ... and D(C(n)) over the arithmetic
 *    progression C(n) = (3q^2+1)/2 + 3q^2 j, both segmented and division-free.
 *  - q >  Q0: k <= N/Q0^2 is small, so D(k) comes from a table and C(n) is
 *    factored with Pollard rho.
 * Every hit is printed (n with two square factors can appear twice).
 * No even n is a solution (see the note), so odd n are enough.
 *
 * Build: cc -O3 -fopenmp nonsquarefree_scan.c -o nonsquarefree_scan -lm
 * Run:   ./nonsquarefree_scan N Q0 [QMIN QLO QHI MT]
 *   QMIN       smallest q for the sieve part (default 3)
 *   QLO..QHI   range of q for the factoring part (default all q > Q0;
 *              give QLO > QHI to skip it)
 *   MT         test mode: report n with D(C(n)) == C(D(n)) mod MT instead of
 *              equality, to compare with brute_small (default 0 = exact)
 * Full run for the note: ./nonsquarefree_scan 2243018819997 3000
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64; typedef unsigned __int128 u128; typedef int64_t i64;
static u64 *P; static int NP;
static u64 C(u64 n){return (n&1)?(3*n+1)/2:n/2;}
static long long MT_; static int match(u64 a,u64 b){ return MT_? ((long long)a-(long long)b)%MT_==0 : a==b; }
static u64 inv_mod(u64 a,u64 m){ i64 t=0,nt=1; i64 r=m,nr=a%m; while(nr){i64 q=r/nr,x; x=t-q*nt;t=nt;nt=x; x=r-q*nr;r=nr;nr=x;} if(t<0)t+=m; return t;}
// D of x_i = a + d*(j0+i), i<L, gcd(a,d)=1; primes dividing d never divide x_i. Division-free inner loop.
static void apD(u64 a,u64 d,u64 j0,size_t L,const u64*dinv,u64*Dv,u64*R){
  for(size_t i=0;i<L;i++){R[i]=1;Dv[i]=0;}
  u64 xmax=a+d*(j0+L-1);
  for(int k=0;k<NP;k++){u64 p=P[k]; if(p*p>xmax)break; if(d%p==0)continue;
    u64 pe=p, inv=dinv[k] % p; // inverse of d mod pe
    for(;;){
      u64 x0=(a%pe + (u64)((u128)(d%pe)*(j0%pe)%pe))%pe;
      u64 st=(u64)((u128)((pe-x0)%pe)*inv%pe);
      if(st<L){ u64 x=a+d*(j0+st); u64 qv=x/pe; u64 c=pe/p; u64 step=d;
        for(size_t i=st;i<L;i+=pe){ Dv[i]+=qv*c; R[i]*=p; qv+=step; } }
      if(pe > xmax/p) break;
      u64 npe=pe*p; // lift inverse mod npe: inv' = inv*(2 - d*inv) mod npe
      u64 dm=d%npe; u64 t=(u64)((u128)dm*inv%npe); u64 two=(2+npe-t)%npe; inv=(u64)((u128)inv*two%npe);
      pe=npe;
    }
  }
  for(size_t i=0;i<L;i++){ u64 x=a+d*(j0+i); if(R[i]<x) Dv[i]+=R[i]; }
}
// ---- Pollard rho for large-q part ----
static u64 mulm(u64 a,u64 b,u64 m){return (u128)a*b%m;}
static u64 powm(u64 a,u64 e,u64 m){u64 r=1;a%=m;while(e){if(e&1)r=mulm(r,a,m);a=mulm(a,a,m);e>>=1;}return r;}
static int isprime(u64 n){ if(n<2)return 0; static const u64 sp[]={2,3,5,7,11,13,17,19,23,29,31,37};
  for(int i=0;i<12;i++){if(n%sp[i]==0)return n==sp[i];}
  u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;}
  for(int i=0;i<12;i++){u64 x=powm(sp[i],d,n); if(x==1||x==n-1)continue; int ok=0;
    for(int r=1;r<s;r++){x=mulm(x,x,n); if(x==n-1){ok=1;break;}} if(!ok)return 0;}
  return 1;}
static u64 gcdu(u64 a,u64 b){while(b){u64 t=a%b;a=b;b=t;}return a;}
static u64 rho(u64 n){ if(n%2==0)return 2; for(u64 c=1;;c++){ u64 x=2,y=2,dd=1,q=1,ys=2; u64 m=128,r=1;
    do{ x=y; for(u64 i=0;i<r;i++) y=(mulm(y,y,n)+c)%n; u64 k=0;
      do{ ys=y; for(u64 i=0;i<m && i<r-k;i++){ y=(mulm(y,y,n)+c)%n; q=mulm(q,(x>y?x-y:y-x),n);} dd=gcdu(q,n); k+=m;}while(k<r && dd==1);
      r*=2;}while(dd==1);
    if(dd==n){ do{ ys=(mulm(ys,ys,n)+c)%n; dd=gcdu((x>ys?x-ys:ys-x),n);}while(dd==1);}
    if(dd!=n) return dd; }}
static u64 Dfac_rec(u64 n,u64 orig){ // returns sum over prime factors with multiplicity of orig/p, for factor n of orig
  if(n==1)return 0; if(isprime(n)) return orig/n; u64 f=rho(n); return Dfac_rec(f,orig)+Dfac_rec(n/f,orig);}
static u64 Dfull(u64 n){ u64 s=0,m=n; for(int k=0;k<NP && k<200;k++){u64 p=P[k]; if(p*p>m)break; while(m%p==0){m/=p;s+=n/p;}}
  if(m>1) s+=Dfac_rec(m,n); return s;}
int main(int argc,char**argv){
  u64 N=strtoull(argv[1],0,10), Q0=strtoull(argv[2],0,10); u64 QMIN=(argc>3)?strtoull(argv[3],0,10):3; u64 QLO=(argc>4)?strtoull(argv[4],0,10):0, QHI=(argc>5)?strtoull(argv[5],0,10):~0ULL; int SMALL=(QMIN<=Q0); MT_=(argc>6)?atoll(argv[6]):0;
  u64 lim=(u64)sqrtl((long double)(1.5L*N))+100; char*c=calloc(lim+1,1); P=malloc(8*lim); NP=0;
  for(u64 i=2;i<=lim;i++) if(!c[i]){P[NP++]=i; for(u64 j=i*i;j<=lim;j+=i)c[j]=1;}
  // small-k D table for large-q part
  u64 KM=(QLO>QHI)?2:N/(Q0*Q0)+2; u64 *Dk=calloc(KM+1,8); { u64 *sp=calloc(KM+1,8); for(u64 i=2;i<=KM;i++) if(!sp[i]) for(u64 j=i;j<=KM;j+=i) if(!sp[j])sp[j]=i; for(u64 i=2;i<=KM;i++){u64 p=sp[i]; Dk[i]=i/p+p*Dk[i/p];} free(sp);}
  // ---- small q ----
  size_t L=1<<20;
  for(int qi=1;qi<NP && SMALL;qi++){ u64 q=P[qi]; if(q>Q0)break; if(q<QMIN)continue; u64 q2=q*q; if(q2>N)break;
    u64 J=(N/q2+1)/2; // k=2j+1<=N/q2
    u64 dC=3*q2, aC=(3*q2+1)/2;
    u64 *dinvC=malloc(8*NP), *dinvK=malloc(8*NP);
    for(int k=0;k<NP;k++){u64 p=P[k]; dinvC[k]=(dC%p)?inv_mod(dC%p,p):0; dinvK[k]=(p>2)?(p+1)/2:0;}
    u64 nseg=(J+L-1)/L;
    #pragma omp parallel
    { u64 *D1=malloc(8*L),*R1=malloc(8*L),*D2=malloc(8*L),*R2=malloc(8*L);
      #pragma omp for schedule(dynamic,1)
      for(u64 s=0;s<nseg;s++){ u64 j0=s*L; size_t len=(J-j0<L)?(J-j0):L;
        apD(1,2,j0,len,dinvK,D1,R1);          // D(k), k=2j+1
        apD(aC,dC,j0,len,dinvC,D2,R2);        // D(C(n))
        for(size_t i=0;i<len;i++){ u64 k=2*(j0+i)+1; if(k==1){D1[i]=0;} u64 n=q2*k;
          u64 Dn=2*q*k+q2*D1[i];
          if(match(D2[i],C(Dn))){
            #pragma omp critical
            {printf("HIT n=%llu q=%llu k=%llu D=%llu DC=%llu\n",(unsigned long long)n,(unsigned long long)q,(unsigned long long)k,(unsigned long long)Dn,(unsigned long long)D2[i]);fflush(stdout);}
          }}
      }
      free(D1);free(R1);free(D2);free(R2);
    }
    free(dinvC);free(dinvK);
    fprintf(stderr,"done q=%llu\n",(unsigned long long)q);
  }
  // ---- large q ----
  int qstart=0; while(qstart<NP && P[qstart]<=Q0) qstart++;
  #pragma omp parallel for schedule(dynamic,8)
  for(int qi=qstart;qi<NP;qi++){ u64 q=P[qi]; u64 q2=q*q; if(q2>N)continue; if(q<QLO||q>QHI)continue;
    for(u64 k=1;q2*k<=N;k+=2){ u64 n=q2*k; u64 Dn=2*q*k+q2*Dk[k]; u64 Cn=(3*n+1)/2;
      if(match(Dfull(Cn),C(Dn))){
        #pragma omp critical
        {printf("HIT n=%llu q=%llu k=%llu (largeq)\n",(unsigned long long)n,(unsigned long long)q,(unsigned long long)k);fflush(stdout);}
      }}
  }
  fprintf(stderr,"ALLDONE\n");
  return 0;}
