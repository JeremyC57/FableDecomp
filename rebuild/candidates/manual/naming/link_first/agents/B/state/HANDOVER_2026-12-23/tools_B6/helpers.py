"""helpers.py kNN [OBJBASE]: strong external definitions of functions in the new object that neither HEAD's object defines nor are the row's own name; and named helpers in the new text"""
import subprocess,sys,os,re,glob
P='LANEROOT/p9_b6/';k=sys.argv[1];O=P+k+'/'+(sys.argv[2] if len(sys.argv)>2 else 'l1')

N=lambda s:re.sub(r'A0x[0-9a-f]{8}','A0x',s)
def D(o):
    r=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; d={}
    for b in r.split('Symbol {')[1:]:
        g=lambda f:(re.search(f+r': (.*)',b) or [0,''])[1]
        if 'External' in g('StorageClass') and 'UNDEF' not in g('Section') and 'IMAGE_SYM_UNDEFINED' not in g('Section') and 'Function' in g('ComplexType'): d[N(g('Name'))]=g('Section')
    s=subprocess.run(['llvm-readobj','--sections','--symbols',o],capture_output=True,text=True).stdout
    sel={}
    for b in s.split('Symbol {')[1:]:
        m=re.search(r'Section: (\S+) \((\d+)\)',b); q=re.search(r'Selection: (\w+)',b)
        if m and q: sel[m[2]]=q[1]
    return {n:sel.get(re.search(r'\((-?\d+)\)',x)[1] if re.search(r'\((-?\d+)\)',x) else '','strong') for n,x in d.items()}
for f in sorted(glob.glob(P+k+'/thin/*.cpp')):
    a=os.path.basename(f)[:8]; t=open(f,encoding='utf-8',errors='replace').read(); leaf=re.search(r'^// Leaf: (\S+)',t,re.M); leaf=N(leaf[1]) if leaf else ''
    try: n,h=D(O+'/n/'+a+'.obj'),D(O+'/h/'+a+'.obj')
    except Exception as e: print(a,'?',e); continue
    x=[s for s,v in n.items() if v not in('Any',) and h.get(s) in (None,'Any') and not (leaf and s.startswith(leaf))]
    if x: print(a,'NEW STRONG',[s[:110] for s in x],'inc' if '../src' in t or 'src/compiled' in t else '')
    y=[l for l in t.split('\n') if re.search(r'AddressOf|Emit|Force|KeepAlive|Instanti[a-z]*\(|Anchor|Witness',l) and not l.startswith('//')]
    if y: print(a,'HELPER?',[l.strip()[:150] for l in y[:3]],'scaffold' if 'scaffolding' in t else 'NO MARK')
