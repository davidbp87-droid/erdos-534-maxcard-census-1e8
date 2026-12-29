#!/usr/bin/env python3
"""Adversarial checks, stdlib only. Definition-level brute force for small N,
direct Ahlswede-Khachatrian set construction to 5000, table/exceptional
consistency, and negative controls (tampering must be detected)."""
import csv, gzip, itertools, json, math, os, sys
def primes_of(n):
    r=[]; d=2
    while d*d<=n:
        if n%d==0:
            r.append(d)
            while n%d==0: n//=d
        d+=1 if d==2 else 2
    if n>1: r.append(n)
    return r
def ak_set(N,j):
    qs=primes_of(N); P=1
    for q in qs[:j]: P*=q
    D=[2*q for q in qs[:j]]+[P]
    return {m for d in D for m in range(d,N+1,d)}
def f_direct(N):
    if N==1: return 1,0
    best,jb=0,0
    for j in range(1,len(primes_of(N))+1):
        s=len(ak_set(N,j))
        if s>best: best,jb=s,j
    return best,jb
def f_count(N):
    if N==1: return 1,0
    qs=primes_of(N); best,jb=0,0
    for j in range(1,len(qs)+1):
        P=1
        for q in qs[:j]: P*=q
        D=[2*q for q in qs[:j]]+[P]; sz=0
        for mask in range(1,1<<len(D)):
            l=1; bits=0
            for k,d in enumerate(D):
                if mask>>k&1:
                    bits+=1; l=l*d//math.gcd(l,d)
                    if l>N: break
            if l<=N: sz+= (N//l) if bits%2 else -(N//l)
        if sz>best: best,jb=sz,j
    return best,jb
def f_brute(N):
    # largest A subset of [1..N], N in A, pairwise gcd>1: exhaustive subsets
    best=1
    for mask in range(1<<(N-1)):
        A=[i+1 for i in range(N-1) if mask>>i&1]+[N]
        if len(A)<=best: continue
        if all(math.gcd(a,b)>1 for a,b in itertools.combinations(A,2)): best=len(A)
    return best
def main():
    for N in range(1,17):
        assert f_brute(N)==f_direct(N)[0], ("brute",N)
    print("brute-force definition agreement N<=16 OK")
    # admissibility + contains N for every AK set, N<=200
    for N in range(2,201):
        for j in range(1,len(primes_of(N))+1):
            A=ak_set(N,j); assert N in A
            assert all(math.gcd(a,b)>1 for a,b in itertools.combinations(sorted(A),2)), (N,j)
    print("AK sets admissible, contain N, N<=200 OK")
    res=json.load(open("results.json"))
    # table consistency with direct construction to 5000 + decade rows
    rows={}
    opener=gzip.open if os.path.exists("table.csv.gz") else open
    fn="table.csv.gz" if os.path.exists("table.csv.gz") else "table.csv"
    with opener(fn,"rt") as fh:
        next(fh)
        for line in fh:
            a,b,c=line.split(","); N=int(a)
            if N<=5000 or N in (75647,980837,1000000,10000000):
                rows[N]=(int(b),int(c))
    for N,(f,j) in rows.items():
        exp=f_direct(N) if N<=5000 else f_count(N)
        assert (f,j)==exp, ("table",N,f,j,exp)
    print(f"table rows checked vs direct construction: {len(rows)} OK")
    assert rows[2431][0]==256
    # exceptional list: every row really exceptional, count matches results
    exc=list(csv.DictReader(open("exceptional.csv")))
    exp=res["exceptional_1e8"]
    if os.path.exists("census.log"):
        lines=[json.loads(l) for l in open("census.log") if l.strip()]
        exp=lines[-1]["exceptional"]
    assert len(exc)==exp, (len(exc),exp)
    for row in exc[::997]+exc[-1:]:
        N=int(row["N"]); f,j=f_count(N)
        assert f==int(row["f"]) and j==int(row["j"])
        assert f>max(int(row["C1"]),int(row["C2"]))
    print(f"exceptional rows {len(exc)}, sampled recheck OK")
    # negative controls: tampered values must fail the same checks
    assert f_direct(2431)[0]!=255
    bad=dict(rows); bad[2431]=(255,3)
    assert any(bad[N]!=f_direct(N) for N in bad)
    # wrong divisor family {q_i} instead of {2q_i,P} gives a different (inadmissible) count at 2431
    wrong={m for q in primes_of(2431) for m in range(q,2432,q)}
    assert len(wrong)!=256
    assert any(math.gcd(a,b)==1 for a,b in itertools.combinations(sorted(wrong),2))
    print("negative controls OK (tamper / wrong family detected)")
    print("ALL CHECKS PASS")
if __name__=="__main__": main()
