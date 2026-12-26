# Submission — Erdős problem #937

Finite computational partial result for Erdős problem #937 (infinitely many
four-term arithmetic progressions of pairwise coprime powerful numbers),
which was proved by Bajpai–Bennett–Chan (2024). This package does **not**
solve the problem (already solved) and claims no prize; it bounds how small
an example can be.

## Result

There is **no** progression a, a+d, a+2d, a+3d (d>0) of pairwise coprime
powerful numbers (p|n ⇒ p²|n) with a+3d ≤ 10^10.

- Odd powerful numbers ≤ 10^10: 79,487. Pairs (a, a+d) examined after the
  forced-parity reduction below: 1,475,895,651.
- Coprime powerful triples a, a+d, a+2d with room for a fourth term
  (a+3d ≤ 10^10): 19,302; none extends to a coprime powerful fourth term.
- Largest such triple (by third term): a=9,850,761,001, d=45,539,140,
  terms 9850761001, 9896300141, 9941839281.

Context: the smallest example known to Bajpai–Bennett–Chan (2023 preprint)
has N with 64 digits, so the gap between 10^10 and the smallest known
example is enormous. No
exhaustive lower bound of this form was located in searches on
2026-12-25 (OEIS A001694 b-file/Links and A360883 checked; no
erdosproblemaday submission and no December-2026 Zenodo/DataCite claim for
#937 located in dated searches that day — a dated search, not a priority
proof). The problem is not untouched: it is proved and Lean-formalised.

## Method

Parity forces all terms odd: if d is odd, two terms are even; if d is even
and a is even, all terms are even — either way two terms share the prime 2.
So a, d even/odd respectively and every term is odd. `solve937.c` generates
odd powerful numbers ≤ X in the form a²b³ (a,b odd, b squarefree — the
unique such representation), hash-indexes them, and checks every pair
(a, a+d) with a+3d ≤ X for powerful a+2d, a+3d and pairwise coprimality.
Full run: `./solve937 10000000000` (results937.txt; ~17 s CPU).

## Verification

`python3 verify.py` (stdlib) independently generates powerful numbers
≤ 2·10^6 by a factorisation sieve, checks the a²b³ generation agrees,
brute-forces **all** powerful pairs (no parity reduction), finds 0 coprime
quads, and negative controls: non-coprime quads exist (e.g. 36,72,108,144)
and are rejected by the gcd test; 12 and 18 are rejected as non-powerful.
`./run.sh` reproduces X=10^8 (0 quads, 1,880 coprime triples) plus verify.py.
See ADVERSARIAL.md for the self-audit (no independent reviewer; depth limit).

## Authorship and disclosure

- Submitted by: David Balsa <davidbp87@gmail.com>
- Consent to publish: yes.
- AI disclosure: this work was carried out with Muse (Meta) Spark 1.3.
  David Balsa authorized the work and did not personally check the mathematics.
- Peer review: none. This is an unrefereed computational partial result;
  it does not claim a complete solution of the problem or any prize.

Repository: https://github.com/davidbp87-droid/erdos-937-coprime-powerful-4ap-1e10
