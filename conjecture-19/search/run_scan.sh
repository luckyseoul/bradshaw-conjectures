#!/bin/sh
# Full minimality scan for Conjecture 19, in resumable chunks (about 1-2 hours on 4 cores).
# Finished chunks are listed in scan-logs/chunks.log; rerunning skips them.
set -e
cd "$(dirname "$0")/.."
N=2243018819997
cc -O3 -fopenmp search/nonsquarefree_scan.c -o search/nonsquarefree_scan -lm
mkdir -p scan-logs
run(){ tag=$1; shift
  grep -qx "$tag" scan-logs/chunks.log 2>/dev/null && return 0
  ./search/nonsquarefree_scan $N "$@" > scan-logs/hits_$tag.txt 2> scan-logs/err_$tag.txt
  grep -q ALLDONE scan-logs/err_$tag.txt && echo "$tag" >> scan-logs/chunks.log; }
# sieve part, q = 3 .. 3000
for b in "3 3" "5 5" "7 50" "53 200" "211 3000"; do set -- $b; run small_$1_$2 $2 $1 1 0; done
# factoring part, 3000 < q <= sqrt(N)
lo=3001; for hi in 4000 6000 10000 20000 50000 150000 600000 1500000; do
  run large_${lo}_$hi 3000 99999 $lo $hi; lo=$((hi+1)); done
echo "hits:"; cat scan-logs/hits_*.txt
