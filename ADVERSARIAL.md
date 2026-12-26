# Adversarial self-audit (no independent reviewer available; same agent)

- Parity reduction: d odd ⇒ terms alternate parity, two even, share prime 2.
  d even, a even ⇒ all even. Hence a odd, d even, all terms odd. Checked
  against brute force over all powerful numbers ≤2·10^6 (verify.py), which
  makes no parity assumption and also finds 0 coprime quads.
- Generation: a²b³ with b squarefree is the unique representation; verify.py
  compares against a factorisation sieve ≤2·10^6 (exact set equality).
  Odd restriction a,b odd is equivalent to the product being odd.
- Pair enumeration bounds: pairs (a,b=a+d) with a+3d≤X ⇔ a≥(3b−X)/2;
  binary search lower bound uses ceil for odd 3b−X. Off-by-one would only
  matter at a+3d=X exactly; brute force at 2·10^6 with the direct condition
  a+3d≤X agrees on quad count (0) — but triple counts are not compared
  between C and Python at the same X in verify.py. Mitigation: run.sh runs
  C at X=10^8; triple count 1,880 there was also obtained by the earlier
  Python pilot at X=10^7 scale logic (0 quads). Residual risk: a boundary
  triple miscount would not affect the headline 0-quad claim unless a quad
  sat exactly at a+3d=X with a at the binary-search boundary; the ceil
  formula includes a=(3b−X)/2 when 3b−X is even, i.e. a+3d=X included.
- Hash collisions: open addressing stores full 64-bit values and compares
  equality; collisions only affect speed, not correctness. Table load ≤1/4.
- gcd: pairwise among all four terms checked (a,b),(a,c),(b,c) for triples
  and (a,e),(b,e),(c,e) for quads. 1 is powerful and coprime to everything;
  included (a=1 possible).
- Negative controls in verify.py: non-coprime quads exist and are rejected;
  12, 18 rejected as non-powerful.
- Claim scope: exhaustive only to last term ≤10^10. No claim about the
  smallest example beyond >10^10, and none about novelty beyond the dated
  searches stated in README.
