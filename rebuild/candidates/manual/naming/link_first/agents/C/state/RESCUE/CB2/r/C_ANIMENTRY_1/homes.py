# homes.py OBJ : every function of OBJ that has a landed home (self_symbols) and a landed source: compile the home (cached in v/hm) and comdat_cmp
import sys,os,re,subprocess
sys.argv,av=['x',''],sys.argv; sys.path.insert(0,os.environ['L']+'/r/C_ANIMENTRY_1'); import tri
R={v:k for k,v in tri.SELF.items()}; M=tri.A+'v/hm/'; os.makedirs(M,exist_ok=True); O=os.path.abspath(av[1])
for m in re.finditer(r'(?m)^(\S+.*?) (\d+) \[',tri.leafs(O)):
    a=R.get(m[1])
    if not a or m[1].startswith('??_7'): continue
    k=tri.A+'e/%s.obj'%a if os.path.exists(tri.A+'e/%s.obj'%a) else M+a+'.obj'
    if not os.path.exists(k): open(M+a+'.cpp','w',encoding='latin-1').write(tri.src(a)); print(tri.cc(M+a+'.cpp',k,a)[:150],end='')
    print(a,m[2],tri.cmp(m[1],k,O) if os.path.exists(k) else 'home not compiled',m[1][:70])
