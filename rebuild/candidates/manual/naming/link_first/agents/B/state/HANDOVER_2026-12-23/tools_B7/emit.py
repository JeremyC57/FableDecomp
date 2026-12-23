# emit.py SYMBOL... : landed rows whose object defines the symbol (newest orphan cache entry per row)
import os,sys
N=set(sys.argv[1:]); n={}
for e in os.scandir('LANEROOT/orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in n or m>n[a][0]: n[a]=(m,e.path)
R={}
for a,(m,p) in n.items():
    for l in open(p,encoding='utf-8',errors='replace'):
        k,_,s=l.rstrip('\n').partition('\t')
        if k!='U' and s in N: R.setdefault(s,set()).add(a)
for s in N: print(s[:120],*sorted(R.get(s,())))
