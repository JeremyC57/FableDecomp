"""copies.py ADDR...: every other function in the draft objects that has a home (draft Leaf line, else the bindings of HEAD): bytes against the home; prints those that differ, and names without a home"""
import os,sys,re,glob
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
from neqx import read
import cmpx
t,u=bind(); U=os.environ['L']+'/v12/one03/'; lf={}
for f in glob.glob(U+'src/*.cpp'):
    m=re.search(r'^// Leaf: *(\S+)',open(f,encoding='latin-1').read(),re.M)
    if m: lf.setdefault(m[1],set()).add(os.path.basename(f)[:8])
self_={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t')
    if len(q)>1: self_.setdefault(q[1],set()).add(q[0])
for a in sys.argv[1:]:
    p=U+'obj/%s.obj'%a
    if not os.path.exists(p): continue
    S,Y=read(p); ref={n for s in (S.values() if isinstance(S,dict) else S) if len(s)>2 for _,n,_ in s[2]}; own={k for k,v in lf.items() if a in v}
    for y in Y:
        if y[2]<=0 or y[3] not in(2,3) or not S[y[2]][0].startswith('.text') or y[0].startswith(('.text','$')) or y[0] in own or '?A0x' in y[0]: continue
        g=y[0].replace('??_E','??_G',1); h=lf.get(y[0]) or self_.get(y[0]) or t.get(y[0]) or self_.get(g) or t.get(g); us='' if y[0] in ref else 'unused'
        if not h: os.environ.get('NH') and print(a,'  NOHOME',y[0][:110],us); continue
        r=[(x,cmpx.cmpr(x,p,y[0])) for x in sorted(h)]
        if not any(c[1][0]=='EQUAL' for c in r): print(a,'  COPY DIFFERS',y[0][:110],r[:3],us)
