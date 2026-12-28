"""mkleaf.py OUT DIFF [make] : own name of every row: `// Leaf:` line, then self_symbols.tsv, then the lines of DIFF (address, name; "-" = none)"""
import os,re,sys,hashlib
a=sys.argv[1:];sys.argv=['x'];import lib
W=os.environ['W'];g={}
for x in lib.cat():
    try:m=re.search(r'^// Leaf:\s*(\S+)',open(W+'/'+lib.src(x),errors='replace').read(6000),re.M)
    except Exception:m=None
    if m:g[x]=m[1]
for x,s in lib.selfs().items():
    if s and s[:1] in '?_@':g[x]=s
if len(a)>2:
    h=dict(l.rstrip('\n').split('\t') for l in open(os.environ['LEAFHOMES']))
    open(a[1],'w').write(''.join('%s\t%s\n'%(x,h.get(x,'-')) for x in sorted(set(g)|set(h)) if g.get(x)!=h.get(x)))
for l in open(a[1]):
    x,s=l.rstrip('\n').split('\t');g[x]=s
    if s=='-':del g[x]
t=''.join('%s\t%s\n'%x for x in sorted(g.items()));open(a[0],'w').write(t);print(len(g),hashlib.sha1(t.encode()).hexdigest())
