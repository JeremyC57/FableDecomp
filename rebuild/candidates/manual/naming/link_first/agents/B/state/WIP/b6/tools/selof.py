"""selof.py KDIR : COMDAT selection of each row's leaf at HEAD (try/mk/ADDR.h.obj) and in the kit (try/mk/ADDR.n.obj), both left by mkkit.py; prints the rows that turn from strong to pick-any"""
import sys,os,re,glob,subprocess
R='/opt/fable_lane/p9_b6/'; k=sys.argv[1]
def sel(o,pick):
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; S={}; F=[]
    for b in t.split('Symbol {')[1:]:
        n=re.search(r'Name: (.*)',b)[1]; sec=re.search(r'Section: (\S+) \((-?\d+)\)',b); 
        if not sec: continue
        m=re.search(r'Selection: (\w+)',b)
        if m and n.startswith('.'): S[sec[2]]=m[1]
        elif 'ComplexType: Function' in b and 'External' in b: F.append((n,sec[2]))
    return {n:S.get(s,'none') for n,s in F}
tab={l.split('\t')[0]:l.split('\t')[1] for l in open(R+'wt3/rebuild/oracles/self_symbols.tsv',encoding='utf-8')}
out=[]
for f in sorted(glob.glob(R+k+'/thin/*.cpp')):
    a=os.path.basename(f)[:-4]; leaf=re.search(r'// Leaf: (\S+)',open(f).read())[1]
    h=sel(R+f'try/mk/{a}.h.obj',0); n=sel(R+f'try/mk/{a}.n.obj',0); hs=h.get(tab.get(a,''),h.get(leaf)); hs=hs or (list(h.values())[0] if len(h)==1 else sorted(set(h.values()))); ns=n.get(leaf) or [v for s,v in n.items() if s.startswith(leaf)]
    print(a,hs,ns); 
    if hs in('NoDuplicates','none') and ns in('Any',['Any']): out.append(a)
print(len(out),', '.join('0x'+a.upper() for a in out))
