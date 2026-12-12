/* Brute-force check for the scan: tabulate D on 1..(3N+1)/2 with a smallest-prime-factor
 * sieve and print every odd non-squarefree n <= N with D(C(n)) = C(D(n))
 * (or, given MT > 0, with D(C(n)) == C(D(n)) mod MT).
 * Build: cc -O2 brute_small.c -o brute_small     Run: ./brute_small N [MT]
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64;
int main(int argc, char **argv){
  u64 N = strtoull(argv[1], 0, 10); long long MT = argc > 2 ? atoll(argv[2]) : 0;
  u64 M = (3*N+1)/2 + 2;
  u64 *D = calloc(M+1, 8); unsigned *sp = calloc(M+1, 4); char *sq = calloc(M+1, 1);
  for (u64 i = 2; i <= M; i++) if (!sp[i]) for (u64 j = i; j <= M; j += i) if (!sp[j]) sp[j] = i;
  for (u64 i = 2; i <= M; i++){ u64 p = sp[i], m = i/p; D[i] = m + p*D[m]; sq[i] = sq[m] || (m % p == 0); }
  for (u64 n = 3; n <= N; n += 2){
    if (!sq[n]) continue;
    u64 c = (3*n+1)/2, d = D[n], cd = (d & 1) ? (3*d+1)/2 : d/2;
    if (MT ? ((long long)D[c] - (long long)cd) % MT == 0 : D[c] == cd) printf("%llu\n", (unsigned long long)n);
  }
  return 0;
}
