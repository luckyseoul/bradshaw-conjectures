/* Exhaustive search for solutions of D(C(n)) = C(D(n)) on [A, B).
 * D is the arithmetic derivative (D(1) = 0, D(p) = 1, product rule).
 * C is Bradshaw's halved Collatz map: C(n) = (3n+1)/2 for odd n, n/2 for even n.
 * D is computed with a segmented sieve over n, C(n) for odd n, and C(n) for even n.
 * Build: gcc -O3 -fopenmp commute_search.c -o commute_search -lm
 * Run:   ./commute_search 2 14742475880 | grep ^SOL | awk '{print $2}' | sort -n
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <omp.h>
typedef uint64_t u64;
static u64 *P; static int NP;
static void computeD(u64 lo, size_t len, u64 *D, u64 *R){
  for(size_t i=0;i<len;i++){R[i]=1;D[i]=0;}
  u64 hi=lo+len;
  for(int k=0;k<NP;k++){u64 p=P[k]; if(p*p>hi) break;
    for(u64 pk=p, c=1; pk<hi; ){
      u64 q=(lo+pk-1)/pk; u64 m=q*pk;
      for(size_t i=m-lo;i<len;i+=pk){D[i]+=q*c;R[i]*=p;q++;}
      if(pk>hi/p) break; pk*=p; c*=p;
    }
  }
  for(size_t i=0;i<len;i++){u64 n=lo+i; if(R[i]<n) D[i]+=R[i]; }
  if(lo<=1 && hi>1) D[1-lo]=0; if(lo==0) D[0]=0;
}
static u64 C(u64 n){return (n&1)?(3*n+1)/2:n/2;}
int main(int argc,char**argv){
  u64 A=strtoull(argv[1],0,10), B=strtoull(argv[2],0,10); /* [A,B) */
  u64 L=1<<22;
  u64 lim=(u64)sqrt((double)(3*B))+10; char*c=calloc(lim+1,1); P=malloc(sizeof(u64)*lim); NP=0;
  for(u64 i=2;i<=lim;i++) if(!c[i]){P[NP++]=i; for(u64 j=i*i;j<=lim;j+=i)c[j]=1;}
  u64 nseg=(B-A+L-1)/L; long done=0;
  #pragma omp parallel
  {
    u64 *D1=malloc(8*L),*R1=malloc(8*L),*D2=malloc(8*(L*3/2+8)),*R2=malloc(8*(L*3/2+8)),*D3=malloc(8*(L/2+8)),*R3=malloc(8*(L/2+8));
    #pragma omp for schedule(dynamic,1)
    for(u64 s=0;s<nseg;s++){
      u64 lo=A+s*L, hi=lo+L; if(hi>B)hi=B; size_t len=hi-lo;
      computeD(lo,len,D1,R1);
      u64 olo=(3*lo+1)/2; size_t olen=(3*hi+1)/2-olo+2; computeD(olo,olen,D2,R2);
      u64 elo=lo/2; size_t elen=hi/2-elo+2; computeD(elo,elen,D3,R3);
      for(u64 n=lo;n<hi;n++){ if(n<2) continue;
        u64 cn=C(n); u64 dc=(n&1)?D2[cn-olo]:D3[cn-elo];
        u64 cd=C(D1[n-lo]);
        if(dc==cd){
          #pragma omp critical
          {printf("SOL %llu D=%llu DC=%llu\n",(unsigned long long)n,(unsigned long long)D1[n-lo],(unsigned long long)dc);fflush(stdout);}
        }
      }
      #pragma omp atomic
      done++;
      if(done%200==0){
        #pragma omp critical
        {fprintf(stderr,"progress %ld/%llu\n",done,(unsigned long long)nseg);}
      }
    }
  }
  return 0;
}
