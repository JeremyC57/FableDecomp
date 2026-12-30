"""readers.py HEADER.. : rows whose text reaches the header through includes (text graph, switches not looked at), directly and in all"""
import sys
from base import *
import glob
g=collections.defaultdict(set); inc=re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]',re.M); I=W+'rebuild/include/'
files={p[len(I):]:p for p in glob.glob(I+'**/*.h',recursive=True)}
for n,p in files.items():
    for q in inc.findall(open(p,encoding='latin1').read()):
        for c in(q,os.path.normpath(os.path.dirname(n)+'/'+q)):
            if c in files: g[c].add(n); break
src_={p:{q for q in inc.findall(open(p,encoding='latin1').read())} for p in glob.glob(W+'rebuild/src/compiled/*/*/*.cpp')}
allr=set()
for h in sys.argv[1:]:
    h='engine/'+h if '/' not in h else h; S={h}; t=[h]
    while t:
        for x in g[t.pop()]:
            if x not in S: S.add(x); t.append(x)
    d=sum(h in q for q in src_.values()); r={p for p,q in src_.items() if q&S}; allr|=r; print(h,'direct',d,'in all',len(r),'headers on the way',len(S)-1)
print('rows that read at least one',len(allr))
