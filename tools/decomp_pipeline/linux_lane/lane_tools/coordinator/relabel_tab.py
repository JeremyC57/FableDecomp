import sys,re
# relabel.py addr module leafname : catalog relabel in build_candidates.ps1 Module, functions.tsv name/module, auto-re-candidates name
L=[l.rstrip("\n").split("\t") for l in open(sys.argv[1]) if l.strip()]
bc=open('rebuild/build_candidates.ps1',encoding='utf-8',newline='').read()   # keep CRLF (.gitattributes eol=crlf)
for a,mod,name in L:
    pat=re.compile(r"(Address = '%s'(?:;[ \t]*|\r?\n\s*)Module = ')[^']*(')"%a)   # two-line or one-line catalog entry
    bc,n=pat.subn(lambda m:m.group(1)+mod+m.group(2),bc); assert n==1,(a,n)
open('rebuild/build_candidates.ps1','w',encoding='utf-8',newline='').write(bc)
for f,fn in (('rebuild/manifest/functions.tsv',lambda q,mod,name:(q.__setitem__(1,name),q.__setitem__(2,mod))),('rebuild/oracles/auto-re-candidates.tsv',lambda q,mod,name:q.__setitem__(1,mod+'::'+name))):
    lines=open(f,encoding='utf-8',newline='').read().split('\n'); d={a:(m,n) for a,m,n in L}; hit=0
    for i,l in enumerate(lines):
        q=l.split('\t')
        if q[0] in d: fn(q,*d[q[0]]); lines[i]='\t'.join(q); hit+=1
    assert hit==len(L),(f,hit)
    open(f,'w',encoding='utf-8',newline='').write('\n'.join(lines))
print('ok')
