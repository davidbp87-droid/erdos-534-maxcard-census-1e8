# Adversarial verification
- Pilot at 10^6 reproduced prior EPAD VERIFIED census exactly before scaling.
- verify2.c (spf sieve + recursive inclusion-exclusion, fresh code) agrees
  with census.c at 10^6 and 10^7 on exceptional count, j-histogram, sum_f
  and FNV-1a64 hash.
- verify.py: definition brute force N<=16; AK-set admissibility N<=200;
  direct-construction table check; exceptional sample recheck; negative
  controls (tamper, wrong family) detected.
- Edge cases: N=1 (f=1,j=0, excluded from j-histogram); even N (f=N/2,j=1);
  prime N (f=1); j=2 never smallest maximiser in range (convention stated).
- Clean-copy run: see run.sh; tested from a fresh copy at reduced limit,
  full-limit artefacts are the committed census.log/checkpoint/table.
