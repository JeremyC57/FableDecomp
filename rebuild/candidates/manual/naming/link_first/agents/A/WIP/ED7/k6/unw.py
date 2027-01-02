"""unw.py : the six unwind rows: the old `// Leaf:` line gets the name that self_symbols.tsv and the source of the parent have; into st/"""
import os,glob,re; W=os.environ['W'].rstrip('/')+'/'; K=os.path.dirname(os.path.abspath(__file__))+'/'
import sys; sys.path.insert(0,K); from src import UNW
S={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv') if '\t' in l}
for a in UNW:
    f=glob.glob(W+'rebuild/src/compiled/01/21/*_%s.cpp'%a)[0]; t=open(f,newline='').read(); old=re.search(r'// Leaf: (\S+)',t)[1]; par=re.search(r'parent @ 0x([0-9A-F]+)',t)[1].lower(); inc=re.search(r'#include "([^"]+)"',t)[1]; p=os.path.normpath(W+'rebuild/src/'+inc) if inc.startswith('../src') else ''
    p=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%par)[0]; pl=re.search(r'// Leaf: (\S+)',open(p).read()); print(a,old,'->',S[a],'| parent',par,'table',S.get(par)==S[a],'Leaf',pl and pl[1]==S[a])
    o=K+'st/'+f[len(W):]; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w',newline='').write(t.replace('// Leaf: '+old,'// Leaf: '+S[a]))
