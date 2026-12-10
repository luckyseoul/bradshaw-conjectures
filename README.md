# A counterexample to Bradshaw's Conjecture 18

Bradshaw ([J. Integer Seq. 28 (2025), Article 25.1.8](https://cs.uwaterloo.ca/journals/JIS/VOL28/Bradshaw/bradshaw3.pdf)) studied the integers where the arithmetic derivative $D$ and the halved Collatz map $C$ commute, $D(C(n)) = C(D(n))$. His Conjecture 18 says that every solution is a compatible semiprime, with the single exception 606 938 385.

That fails at

$$
n = 14\,742\,475\,879 = 401 \cdot 457 \cdot 80\,447,
$$

a product of three primes, where

$$
C(n) = 22\,113\,713\,819 = 233 \cdot 2\,671 \cdot 35\,533,\qquad D(C(n)) = C(D(n)) = 103\,810\,175 .
$$

It is the least counterexample. An exhaustive search of every integer from 2 to $n$ finds 36 solutions:

- the 30 entries of Bradshaw's Table 1, which confirms his statement that the table is complete below $a_{30} = 6\,022\,735\,799$;
- five further compatible semiprimes: 6 371 331 359, 8 975 589 239, 10 657 078 799, 12 860 887 439 and 13 170 630 899;
- $n$ itself.

The only solutions that are not compatible semiprimes are 606 938 385 and $n$. All 36 are squarefree, in line with Bradshaw's Conjecture 19. $n$ is congruent to 1 mod 3; every other solution is 0 or 2 mod 3.

[Read the one-page note (PDF)](paper/bradshaw-counterexample.pdf)

## Definitions

- $C(n) = (3n+1)/2$ for odd $n$ and $C(n) = n/2$ for even $n$.
- $D(1) = 0$, $D(p) = 1$ for primes $p$, and $D(ab) = aD(b) + bD(a)$.
- Semiprimes $pq$ and $rs$ are compatible when $r$ and $s$ are the roots of $2x^2 - (p+q)x + 3pq + 1 = 0$, so that $C(pq) = rs$ and $r + s = (p+q)/2$.

## Files

| Path | Contents |
| --- | --- |
| `paper/bradshaw-counterexample.tex`, `.pdf` | The note |
| `search/commute_search.c` | Segmented-sieve search for $D(C(n)) = C(D(n))$ on an interval, C with OpenMP |
| `search/solutions.txt` | The 36 solutions in $2 \le n \le 14\,742\,475\,879$ |
| `verify/verify_witness.py` | Standard-library check of every number in the note, of each listed solution, and of compatibility for the semiprimes |
| `verify/enumerate_witness.c` | The enumeration described in the note's last paragraph; it finds exactly the displayed witness |
| `verify/brute_small.py` | Independent brute-force solver used to check the sieve on small ranges |
| `reproduce.sh` | Runs the checks; `./reproduce.sh --full` also reruns the exhaustive search |

## Reproduce

```sh
./reproduce.sh          # seconds
./reproduce.sh --full   # exhaustive search up to n, about an hour on four cores
```

Compile the note with `latexmk -pdf -cd paper/bradshaw-counterexample.tex`.

## References

1. Z. P. Bradshaw, On a family of solutions to arithmetic differential equations involving the Collatz map. *J. Integer Seq.* 28 (2025), Article 25.1.8.
2. E. J. Barbeau, Remarks on an arithmetic derivative. *Canad. Math. Bull.* 4 (1961), 117–122. doi:10.4153/CMB-1961-013-0

AI tools assisted with the search, verification, and drafting.
