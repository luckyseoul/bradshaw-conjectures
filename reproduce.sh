#!/bin/sh
# Reproduce every claim in the note. Needs a C compiler with OpenMP and Python 3.
set -e
cd "$(dirname "$0")"
echo "== 1. Witness: factorizations, D, C, primality; all listed solutions are solutions; compatibility of the semiprimes"
python3 verify/verify_witness.py search/solutions.txt
echo "== 2. The enumeration described in the note (a <= b <= 500, u <= 500, u <= v <= 5000)"
cc -O2 verify/enumerate_witness.c -o verify/enumerate_witness && ./verify/enumerate_witness
echo "== 3. Brute-force check of the sieve on 2..2,000,000"
python3 verify/brute_small.py 2000000
cc -O3 -fopenmp search/commute_search.c -o search/commute_search -lm
./search/commute_search 2 2000001 2>/dev/null | awk '/^SOL/{print $2}' | sort -n | tr '\n' ' '; echo
if [ "$1" = "--full" ]; then
  echo "== 4. Exhaustive search of 2..14742475879 (about an hour on 4 cores)"
  ./search/commute_search 2 14742475880 2>/dev/null | awk '/^SOL/{print $2}' | sort -n > search/solutions_rerun.txt
  diff search/solutions.txt search/solutions_rerun.txt && echo "full search matches search/solutions.txt"
else
  echo "Run ./reproduce.sh --full for the exhaustive search up to n."
fi
