# Logs of the minimality scan behind the note

The scan covered every odd n <= 2,243,018,819,997 divisible by q^2 for an odd prime q.
It ran on 11-12 December 2026 in chunks, because the machine restarted twice.

- `small_3_3`, `small_5_5`: sieve part for q = 3 and q = 5, run with an earlier build of
  `nonsquarefree_scan.c` (same algorithm, without the chunking arguments). Each printed
  `done q=...` when its sieve finished; the process was then stopped, so these two logs have
  no `ALLDONE` line. The q = 3 chunk prints the one hit, n = 2,243,018,819,997 itself.
- `small_7_50`, `small_53_200`, `small_211_3000`: sieve part for 7 <= q <= 3000.
- `large_*`: factoring part for 3000 < q <= 1,500,000 (sqrt(N) is about 1,497,671).

`chunks.log` lists the finished chunks; `../search/run_scan.sh` reruns the whole scan with the
current source and skips anything listed in its own `chunks.log`, so move this file aside first.
