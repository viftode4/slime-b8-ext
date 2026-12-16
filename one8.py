import json,sys
codes=json.load(open('component.json'))
ci=int(sys.argv[1]);S=eval(sys.argv[2]);g=codes[ci]['rows'];n=40
keep=[j for j in range(n) if j not in S]
def pu(x):return sum(((x>>j)&1)<<k for k,j in enumerate(keep))
def sp(x):return sum(((x>>j)&1)<<k for k,j in enumerate(S))
# span D, group by S-part: rep punctured
reps={}
basis=g[:]
# enumerate all 2^12 words
ws=[0]
for r in g: ws+= [w^r for w in ws]
for w in ws:
    s=sp(w)
    if s not in reps: reps[s]=pu(w)
    # rep any
bs=g[:]
for j in S:
    r=next((x for x in bs if x>>j&1),None)
    if r: bs=[x^(r if x>>j&1 else 0) for x in bs if x!=r]
print(len(bs),*[pu(x) for x in bs])
print(len(reps))
for s,p in reps.items(): print(bin(s).count('1'),p)
