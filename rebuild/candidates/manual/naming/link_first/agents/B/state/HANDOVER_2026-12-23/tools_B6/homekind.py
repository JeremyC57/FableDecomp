"""homekind.py kNN OBJDIR HEADOBJDIR : kind (strong/any) of every row's own function now and at HEAD, from the COMDAT selection"""
import subprocess,sys,re,glob,os
P='LANEROOT/p9_b6/'; K,N,H=sys.argv[1:]
S={l.split('\t')[0]:l.split('\t')[1] for l in open(P+'wt3/rebuild/oracles/self_symbols.tsv') if '\t' in l}
def st(o,want):
    if not os.path.exists(o): return '?'
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout.split('  Symbol {')[1:]
    sel={}
    for s in t:
        m=re.search(r'Section: \S+ \((\d+)\)',s); q=re.search(r'Selection: (\w+)',s)
        if m and q: sel[m[1]]=q[1]
    for s in t:
        if re.search(r'Name: (\S+)',s)[1]==want:
            m=re.search(r'Section: \S+ \((-?\d+)\)',s)[1]
            return 'undef' if m=='0' else {'Any':'any'}.get(sel.get(m),'strong')
    return 'none'
for f in sorted(glob.glob(P+K+'/thin/*.cpp')):
    a=os.path.basename(f)[:8]; n=re.search(r'// Leaf: (\S.*)',open(f).read())[1].strip(); h=S.get(a,n)
    x,y=st(f'{N}/{a}.obj',n),st(f'{H}/{a}.obj',h)
    print(a,y,'->',x,'CHANGE' if (x,y)==('any','strong') else '')
