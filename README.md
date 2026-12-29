# Erdős Problem #791 — a 26-element additive 2-basis of range 230

**Claim class: finite partial result.** This is not a complete solution of
Erdős #791, not an emerald/diamond, and not prize-eligible. No asymptotic
progress is claimed.

## Problem

Let $g(n)$ be the minimal size of $A\subseteq\{0,\dots,n\}$ with
$\{0,\dots,n\}\subseteq A+A$ (finite additive 2-basis). Estimate $g(n)$; in
particular is $g(n)\sim 2\sqrt n$? (The asymptotic question is open-ended;
the displayed guess is false by the published bounds
$(2.181\ldots+o(1))n\le g(n)^2\le(3.458\ldots+o(1))n$, Yu 2015 / Kohonen 2017.)

Dual function: $R(m)=\max\{N:\exists A,\ |A|\le m,\ [0,N]\subseteq A+A\}$,
so $g(n)=\min\{m:R(m)\ge n\}$. Exact values are published through
$R(25)=212$ (OEIS A001212; Kohonen–Corander 2014, extremal bases of length
$k=24$ in their notation, where length = elements − 1). For 26 elements the
best lower bound we could locate was $R(26)\ge228$, from Kohonen's extremal
*restricted* basis of length $k=25$ (J. Integer Seq. 17 (2014), Art. 14.6.8,
Table 3 / Example 10). An Erdős Problem a Day partial submission (sources
frozen 2026-12-25, reviewed 2026-12-26) recorded exact $g(n)$ for
$n\le228$, bounds for $229\le n\le562$, and explicitly left open whether a
26-element basis covers 229.

## Result

The explicit 26-element set

```
A = {0,1,3,4,5,8,14,20,26,32,38,44,50,56,62,65,66,67,69,70,
     141,143,150,151,158,160}
```

satisfies $[0,230]\subseteq A+A$ (and $231\notin A+A$). Hence:

- $R(26)\ge230$ (improving the located bound 228 by 2);
- $g(229)=g(230)=26$ exactly, **conditional on the published exact value
  $R(25)=212$**, which forces $g(n)\ge26$ for $n>212$; the witness gives
  $g(n)\le26$ for $n\le230$. This extends the exact table of $g(n)$ from
  $n\le228$ to $n\le230$ under the same condition as the $213$–$228$ part
  of the earlier table.

Structure: with $L$ the first 20 elements and
$H=\{141,143,150,151,158,160\}$, one has $L+L=[0,140]$ exactly and
$L+H=[141,230]$ exactly (two-cluster basis).

**Not claimed:** $R(26)=230$ exactly. No exhaustive upper-bound proof is
given; heuristic searches for range $\ge231$ (5 minutes, 4 parallel runs,
plus earlier SA/SAT attempts) found nothing, which is not a proof.

## Novelty check (2026-12-29, before computing and repeated before publishing)

Searched, with no 26-element basis of range $>228$ and no exact
$g(229)$/$g(230)$ located: OEIS A001212 (b-file 24 terms ending 212;
Links/comments via search) and A066063 (b-file $n=0..65$, $a(65)=14$);
OEIS A123509 (Rohrbach, terms through $a(25)=213$); Zenodo/DataCite and web
for "Erdos Problem 791" (December 2026 deposits concern asymptotic bounds,
e.g. Eriksson/Aten/Zaretsky, not finite range-230 witnesses); Erdős Problem
a Day #791 (partial submission above, exact only to 228, $R(26)$ explicitly
unsettled); teorth/erdosproblems (only issue located: "Link 791 to
A066063"); GitHub repos for #791 (asymptotic-bound formalizations);
Kohonen 2014/2015 restricted-basis tables (extremal restricted range for
length 25 is 228; general $n_2(k)$ unknown for $k\ge25$). A negative search
does not prove priority; the claim is "not located in the sources above".

## Method

Guided local search in C (`search_gls.c`): dynamic penalty weights on
uncovered sums, focused moves covering a random uncovered sum, restarts
from the restricted 228 basis profile; run under `nice -n 10` with
checkpoint logs (`loggls229.txt`, `loggls230.txt`; witness found at
$N=229$, seed 111, restart 7, and independently at $N=230$, seed 222,
restart 2 — same set). Follow-up searches at $N=231,232,234,236$ from this
witness found no covering set (`logb231.txt` sample included).

Verification is independent of the search code, in two implementations:
`verify.py` (pure Python, from the definition, including negative controls:
dropping/shifting elements and $N=231$ must fail, and the known restricted
basis covers 228 but not 229) and `verify2.c` (C bitset). Run `./run.sh`.

## Disclosure

Author: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
Produced with Muse (Meta) Spark 1.3. David authorised the work but did not
personally check the mathematics. No peer review.
