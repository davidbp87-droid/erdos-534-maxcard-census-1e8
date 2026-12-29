# Erdős #534 — largest pairwise non-coprime set containing N: exact census to 10^8

Finite partial result only. Erdős #534 asks the largest subset A of {1..N}
containing N with gcd(a,b)>1 for all distinct a,b in A. Ahlswede–Khachatrian
(Acta Arith. 75 (1996), 259–276) proved the maximum f(N) is attained, for some
1<=j<=r (q_1<...<q_r the distinct prime factors of N), by the multiples in
[1,N] of {2q_1,...,2q_j, q_1...q_j}. This package evaluates that theorem; it
is not a new solution of #534 and claims no prize (none is recorded for #534).

## Result (extension x100 of our EPAD VERIFIED census to 10^6, c9f915)

f(N) computed exactly for all N<=10^8 (`table.csv.gz` gives f(N) and the
smallest maximising j for N<=10^7; `exceptional.csv` lists every exceptional
N<=10^8; decade summaries and hashes in `results.json`/`census.log`).

Call N exceptional if f(N) exceeds both original Erdős–Graham candidates
C1=N/q_1 and C2=#{2t<=N:(2t,N)>1}. Then:

- Exactly **386,310** exceptional N<=10^8 (3,706 to 10^6; 37,801 to 10^7),
  first at N=2431 (f=256 vs C2=255).
- Smallest-maximiser j histogram over 2<=N<=10^8: j=1: 99,613,689; j=2: 0;
  j=3: 146,089; j=4: 162,897; j=5: 66,938; j=6: 10,358; j=7: 28; j=8: 0.
  Every N with smallest maximising j>=3 is exceptional, and conversely.
  First occurrence of optimal j=3,4,5,6,7: 2431, 5005, 85085, 1616615,
  37182145.
- Largest excess f(N)-max(C1,C2) for N<=10^8 is **19,606** at N=99,989,461
  (f=10,529,536, C2=10,509,930, j=3).
- Largest ratio f(N)/max(C1,C2) for N<=10^8 is **256/255**, attained uniquely
  at the first exceptional N=2431.
- sum_{N<=10^8} f(N) = 1,650,590,982,204,234; FNV-1a64 of the f-values
  (uint32 LE, N=1..10^8) = da7fd9735fd180bb.

## Method

`census.c`: segmented distinct-prime-factor sieve in blocks of 10^6 with a
checkpoint line per block (`checkpoint.jsonl`), union sizes by
inclusion–exclusion over {2q_1,...,2q_j,q_1...q_j} with lcm capped at N,
C2 in closed form (inclusion–exclusion over prime factors when N odd).
Run under `nice -n 10`; the 10^6 pilot reproduced the prior VERIFIED census
exactly (3,706; j-histogram 996293/0/2031/1387/288).

## Verification (adversarial)

- `verify2.c`: independent second implementation (smallest-prime-factor
  sieve, recursive inclusion–exclusion) agrees exactly at N<=10^7:
  exceptional 37,801, same j-histogram, sum and FNV hash 634cf7d9b5ceff62.
- `verify.py` (stdlib): exhaustive subset brute force from the definition
  for N<=16; every Ahlswede–Khachatrian set admissible and containing N for
  N<=200; table rows to 5000 (plus spot rows) recomputed by direct set
  construction; exceptional list sampled-rechecked; negative controls
  (tampered f(2431)=255 and the wrong divisor family {q_i} are detected).
- Clean-copy `./run.sh 1000000 1000000` regenerates and passes (see
  ADVERSARIAL.md); `./run.sh` with no arguments regenerates the full 10^8
  census (table to 10^7).

## Novelty check (2026-12-29, before computing and again before publishing;
dated search, not a priority proof)

EPAD: only our own VERIFIED 10^6 table (c9f915, reviewed 2026-12-26) found
for #534. OEIS: term search 1,1,1,2,1,3,1,4,3,5,1,6,1,7,5,8,... located no
sequence for f(N) (no b-file/Links to check); exact values 386310/99989461
not found. Zenodo/DataCite: no #534 record located. teorth/erdosproblems:
#534 solved, no OEIS link found. December-2026 claims on neighbouring
#535/#536 do not give this census. Only the exact census to 10^8 is claimed
as new; the theorem is Ahlswede–Khachatrian's.

## Disclosure

Signed: David Balsa <davidbp87@gmail.com>. Publication consent: yes.
Produced with Muse (Meta) Spark 1.3; David authorised the work and did not
personally check the mathematics; no peer review.
