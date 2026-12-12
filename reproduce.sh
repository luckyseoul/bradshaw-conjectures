#!/bin/sh
# Reproduce every claim in the note. Needs a C compiler with OpenMP and Python 3 (standard library only).
#   ./reproduce.sh         quick checks, under a minute
#   ./reproduce.sh --full  also reruns both exhaustive searches (a few hours on four cores)
set -e
cd "$(dirname "$0")"
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT

echo "== Conjecture 18"
echo "-- 1. Witness n = 14742475879, the 36 listed solutions, compatibility of the semiprimes"
python3 -I conjecture-18/verify/verify_witness.py conjecture-18/search/solutions.txt
echo "-- 2. The enumeration in the note (a <= b <= 500, u <= 500, u <= v <= 5000)"
cc -O2 conjecture-18/verify/enumerate_witness.c -o "$B/enumerate_witness" && "$B/enumerate_witness"
echo "-- 3. Sieve against brute force on 2..2,000,000"
python3 -I conjecture-18/verify/brute_small.py 2000000
cc -O3 -fopenmp conjecture-18/search/commute_search.c -o "$B/commute_search" -lm
"$B/commute_search" 2 2000001 2>/dev/null | awk '/^SOL/{print $2}' | sort -n | tr '\n' ' '; echo

echo "== Conjecture 19"
echo "-- 4. Witness n = 2243018819997"
python3 -I conjecture-19/verify/verify_witness.py
echo "-- 5. The family n = 27pr, C(n) = 4st over primes s <= 300,000 (expect exactly five rows)"
python3 -I conjecture-19/search/family_27_4.py 300000
echo "-- 6. Scan against brute force: odd non-squarefree n <= 30,000,000, condition taken mod 97"
cc -O3 -fopenmp conjecture-19/search/nonsquarefree_scan.c -o "$B/nonsquarefree_scan" -lm
cc -O2 conjecture-19/verify/brute_small.c -o "$B/brute_small"
"$B/brute_small" 30000000 97 > "$B/brute.txt"
for Q0 in 3 40 1000; do
  "$B/nonsquarefree_scan" 30000000 $Q0 3 0 99999999 97 2>/dev/null | sed 's/HIT n=\([0-9]*\).*/\1/' | sort -n | uniq > "$B/scan.txt"
  cmp -s "$B/brute.txt" "$B/scan.txt" && echo "Q0=$Q0: $(wc -l < "$B/scan.txt") hits, same as brute force" || { echo "Q0=$Q0: MISMATCH"; exit 1; }
done
echo "-- 7. Exact equation on the same range: brute force finds $("$B/brute_small" 30000000 | wc -l) non-squarefree solutions"

echo "== Conjecture 20"
echo "-- 8. (a,b,n) = (17,7,125) and (3,1,2243018819997)"
python3 -I conjecture-20/verify/verify_witnesses.py

if [ "$1" = "--full" ]; then
  echo "== Full runs"
  "$B/commute_search" 2 14742475880 2>/dev/null | awk '/^SOL/{print $2}' | sort -n > "$B/sol.txt"
  diff conjecture-18/search/solutions.txt "$B/sol.txt" && echo "Conjecture 18 search matches solutions.txt"
  "$B/nonsquarefree_scan" 2243018819997 3000 2>/dev/null | sort -u
  echo "Conjecture 19 scan done; the only hit should be n=2243018819997"
else
  echo "Run ./reproduce.sh --full for both exhaustive searches."
fi
