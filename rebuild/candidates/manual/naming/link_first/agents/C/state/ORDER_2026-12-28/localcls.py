"""localcls.py [KIT..]: ready texts that define a class for which engine/X.h exists and did not do so before (or, with --all, every such text)."""
import os,re,sys
S='/tmp/claude-0/s/912842151751/scratchpad/';W=S+'wt_coord/';H={f[:-2] for f in os.listdir(W+'rebuild/include/engine') if f.endswith('.h')};A=sys.argv[1:];al='--all' in A;A=[a for a in A if a!='--all']
F={};[F.setdefault(l.split('\t')[0],set()).add(l.split('\t')[1]) for l in open(S+'tmp1/ord/KIT_FILES.tsv')]
def loc(x):
    x=re.sub(r'//.*|/\*.*?\*/','',x);inc=set(re.findall(r'#include "engine/(\w+)\.h"',x))
    return {n for m in re.finditer(r'^\s*(?:namespace\s+(\w+)\s*\{\s*)?(?:struct|class)\s+(\w+)\b[^;(){}]*\{',x,re.M) for n in [(m[1]+'_' if m[1] else '')+m[2]] if n in H and n not in inc}
R=S+'tmp1/ord/ready/';want=None if not A else set().union(*(F.get(k,set()) for k in A))
for d,_,G in sorted(os.walk(R)):
    for f in sorted(G):
        p=os.path.relpath(os.path.join(d,f),R)
        if not f.endswith('.cpp') or '/src/' not in d or (want is not None and p not in want):continue
        b=loc(open(R+p,errors='replace').read());a=loc(open(W+p,errors='replace').read()) if os.path.exists(W+p) and not al else set()
        if b-a:print(p,*sorted(b-a),sep='\t')
