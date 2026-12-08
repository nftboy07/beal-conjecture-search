import sys
from math import gcd
mpz=int
def iroot(x,e):
    lo,hi=1,1<<((x.bit_length()+e-1)//e+1)
    while lo<hi:
        m=(lo+hi+1)//2
        if m**e<=x: lo=m
        else: hi=m-1
    return lo, lo**e==x
def pp(x):
    x=mpz(x)
    if x==1: return True
    for e in range(3,64):
        r,ex=iroot(x,e)
        if ex: return True
        if r<2: break
    return False
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])][1:]
bad=0;cop=0;seen=set()
for r in rows:
    u,v,w=map(mpz,r[:3]); g=gcd(u,v)
    assert g==int(r[6])
    if not(u+v==w and pp(u) and pp(v) and pp(w)): bad+=1; print("BAD",r)
    if g==1: cop+=1; print("COPRIME",r)
    seen.add((u,v))
B=int(sys.argv[2]) if len(sys.argv)>2 else 10**19
print("rows",len(rows),"unique",len(seen),"bad",bad,"coprime",cop,"max w",max(int(r[2]) for r in rows),"all<=bound",all(int(r[2])<=B for r in rows))
print("min gcd",min(int(r[6]) for r in rows))
