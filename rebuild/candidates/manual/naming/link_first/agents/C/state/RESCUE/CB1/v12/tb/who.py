"""who.py: for every open table of my rows: the HEAD rows whose object names the table (census), which are open, and the virtuals the shared header declares with every opt-in"""
import os,re,collections,sys,glob
D=os.environ['L']+'/v12/tb/'; S=os.environ['S']; CC=os.environ['CENSUS_CACHE']; sys.path.insert(0,os.environ['L']+'/t'); import lib,hashlib
mine=set(open(D+'rows.lst').read().split()); T=collections.OrderedDict(); 
for l in open(S+'/tmp1/OPEN_TABLES.tsv').read().splitlines()[1:]:
    q=l.split('\t'); rs=re.findall(r'\b00[0-9a-f]{6}\b',q[4])
    if any(a in mine for a in rs): T.setdefault(q[2],[set(),set(),q[1]]); T[q[2]][0].add(q[3]); T[q[2]][1]|=set(rs)
names={n for v in T.values() for n in v[0]}
C=lib.cat(); by=collections.defaultdict(set)
# newest census entry per row
new={}
for e in os.scandir(CC):
    a=e.name[:8]; m=e.stat().st_mtime
    if a not in new or new[a][0]<m: new[a]=(m,e.path)
va=set(T)
for a,(m,p) in new.items():
    if a not in C: continue
    for l in open(p,errors='replace'):
        if l.startswith('??_7'):
            q=l.rstrip('\n').split('\t')
            if q[-1] in va: by[q[-1]].add(a+('' if q[0] in T[q[-1]][0] else '~'))
for t,v in T.items():
    print(t,'|'.join(sorted(v[0])),v[2],'\n    open:',' '.join(sorted(v[1])),'\n    all rows naming it:',len(by[t]),' '.join(sorted(x for x in by[t] if x.strip('~') not in v[1]))[:260])
