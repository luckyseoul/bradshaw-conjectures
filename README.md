# Counterexamples to Bradshaw's Conjectures 18, 19 and 20

Bradshaw ([J. Integer Seq. 28 (2025), Article 25.1.8](https://cs.uwaterloo.ca/journals/JIS/VOL28/Bradshaw/bradshaw3.pdf)) studied the integers where the arithmetic derivative $D$ and the halved Collatz map $C$ commute, $D(C(n)) = C(D(n))$. Three of his conjectures fail.

**Conjecture 18** says that every solution is a compatible semiprime, with the single exception 606 938 385. It fails at

$$
n_1 = 14\,742\,475\,879 = 401 \cdot 457 \cdot 80\,447,\qquad C(n_1) = 233 \cdot 2\,671 \cdot 35\,533,\qquad D(C(n_1)) = C(D(n_1)) = 103\,810\,175 .
$$

**Conjecture 19** says that every solution is squarefree. It fails at

$$
n_2 = 2\,243\,018\,819\,997 = 3^3 \cdot 19\,157 \cdot 4\,336\,523,\qquad C(n_2) = 2^2 \cdot 19\,081 \cdot 44\,082\,179,\qquad D(C(n_2)) = C(D(n_2)) = 3\,364\,704\,635\,036 .
$$

**Conjecture 20** says that for every $a \equiv b \pmod 2$, the solutions of $D(C_{a,b}(n)) = C_{a,b}(D(n))$ are squarefree. It was first refuted by the Omega Institute's Lean certificate at $(a,b) = (17,7)$, $n = 125 = 5^3$, where both sides equal 641 ([trureturing](https://github.com/the-omega-institute/trureturing)). Since $C = C_{3,1}$, $n_2$ is a second, independent counterexample, at Bradshaw's original map.

$n_1$ and $n_2$ are the least counterexamples, $n_2$ both for Conjecture 19 and for Conjecture 20 at $(3,1)$:

- An exhaustive search of every integer from 2 to $n_1$ finds 36 solutions: the 30 entries of Bradshaw's Table 1 (confirming that the table is complete below $a_{30} = 6\,022\,735\,799$), five further compatible semiprimes (6 371 331 359, 8 975 589 239, 10 657 078 799, 12 860 887 439, 13 170 630 899) and $n_1$. All 36 are squarefree.
- No even integer is a solution (Bradshaw, Proposition 2). A scan of every odd $n \le n_2$ divisible by the square of a prime finds only $n_2$.

[Read the two-page note (PDF)](paper/bradshaw-counterexamples.pdf)

## Definitions

- $C(n) = (3n+1)/2$ for odd $n$ and $C(n) = n/2$ for even $n$; more generally $C_{a,b}(n) = (an+b)/2$ for odd $n$.
- $D(1) = 0$, $D(p) = 1$ for primes $p$, and $D(ab) = aD(b) + bD(a)$.
- Semiprimes $pq$ and $rs$ are compatible when $r$ and $s$ are the roots of $2x^2 - (p+q)x + 3pq + 1 = 0$, so that $C(pq) = rs$ and $r + s = (p+q)/2$.

## Files

| Path | Contents |
| --- | --- |
| `paper/bradshaw-counterexamples.tex`, `.pdf` | The note |
| `conjecture-18/search/commute_search.c` | Segmented-sieve search for $D(C(n)) = C(D(n))$ on an interval, C with OpenMP |
| `conjecture-18/search/solutions.txt` | The 36 solutions in $2 \le n \le n_1$ |
| `conjecture-18/verify/verify_witness.py` | Standard-library check of $n_1$, of each listed solution, and of compatibility for the semiprimes |
| `conjecture-18/verify/enumerate_witness.c` | The six-prime enumeration from the note; it finds exactly $n_1$ |
| `conjecture-18/verify/brute_small.py` | Brute-force solver used to check the sieve on small ranges |
| `conjecture-19/verify/verify_witness.py` | Standard-library check of $n_2$ |
| `conjecture-19/search/family_27_4.py` | The family $n = 27pr$, $C(n) = 4st$; prints the five members with $s \le 300\,000$ |
| `conjecture-19/search/nonsquarefree_scan.c` | Scan of odd non-squarefree $n \le N$, C with OpenMP; has a test mode (condition mod $M$) |
| `conjecture-19/search/run_scan.sh` | The full scan up to $n_2$ in resumable chunks |
| `conjecture-19/verify/brute_small.c` | Brute-force solver used to check the scan, including its test mode |
| `conjecture-19/scan-logs/` | Logs of the scan behind the note |
| `conjecture-20/verify/verify_witnesses.py` | Standard-library check of both Conjecture 20 counterexamples, $(17,7,125)$ and $(3,1,n_2)$ |
| `reproduce.sh` | Runs every check; `./reproduce.sh --full` also reruns both exhaustive searches |

## Reproduce

```sh
./reproduce.sh          # under a minute
./reproduce.sh --full   # both exhaustive searches, a few hours on four cores
```

Compile the note with `latexmk -pdf -cd paper/bradshaw-counterexamples.tex`.

## References

1. Z. P. Bradshaw, On a family of solutions to arithmetic differential equations involving the Collatz map. *J. Integer Seq.* 28 (2025), Article 25.1.8.
2. E. J. Barbeau, Remarks on an arithmetic derivative. *Canad. Math. Bull.* 4 (1961), 117–122. doi:10.4153/CMB-1961-013-0
3. The Omega Institute, [trureturing](https://github.com/the-omega-institute/trureturing): the first refutation of Conjecture 20, a Lean certificate at $(a,b,n) = (17,7,125)$.

AI tools assisted with the search, construction, verification, and drafting.
