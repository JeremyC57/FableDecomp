# linkchk.py KDIR : every changed binding of HAND.tsv whose target row does not carry the bound name (self_symbols / Leaf at HEAD, or the kit's own new self)
import sys,os,glob,re
B='LANEROOT/p9_b7/'; K=B+sys.argv[1]+'/'; R=B+'hw/rebuild/'
S={}
for l in open(R+'oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: S.setdefault(q[0],set()).add(q[1])
H=[l.split('\t') for l in open(K+'HAND.tsv').read().split('\n')[1:] if l]; own={h[0]:h[2] for h in H if h[0]==h[3]}
for h in H:
    if h[0]==h[3]: continue
    t=h[3]; n={own[t]} if t in own else set(S.get(t,()))
    if h[2] in n: continue
    f=glob.glob(R+'src/compiled/%s/%s/*_%s.cpp'%(t[:2],t[2:4],t)); lf=re.findall(r'^// *Leaf: *(\S+)',open(f[0],encoding='utf-8',errors='replace').read(),re.M) if f else ['NO ROW']
    if h[2] in lf: continue
    print(h[0],t,'binds',h[2][:150],'| home',[x[:110] for x in n or lf])
