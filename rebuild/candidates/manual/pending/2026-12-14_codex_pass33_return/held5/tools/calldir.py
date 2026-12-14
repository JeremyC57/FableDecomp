# calldir.py <exe> <lo> <hi> : functions (manifest starts) in [lo,hi); every direct call/jmp rel32 edge between them; prints forward edges (caller < callee),
# i.e. the edges that a callee-first (bottom-up) emission of ONE translation unit cannot contain, and a per-function line (callees in window / out of window).
import sys,os,struct,bisect,csv,subprocess,tempfile,re
sys.path.insert(0,os.path.dirname(__file__)); import pecut
R='/home/user/FableDecomp'; img=pecut.load(sys.argv[1]); lo,hi=int(sys.argv[2],16),int(sys.argv[3],16)
starts={}
for r in csv.DictReader(open(R+'/rebuild/manifest/functions.tsv',encoding='utf-8-sig'),delimiter='\t'):
    try: a=int(r['address'],16)
    except: continue
    starts[a]=r['module']+'::'+r['name']
for l in open(R+'/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); starts[int(q[0],16)]=q[1]
keys=sorted(starts); win=[a for a in keys if lo<=a<hi]
def fn_of(t):
    i=bisect.bisect_right(keys,t)-1; return keys[i]
edges=[]
for i,a in enumerate(win):
    end=win[i+1] if i+1<len(win) else hi
    b=pecut.cut(img,a,end-a); f=tempfile.NamedTemporaryFile(delete=False); f.write(b); f.close()
    o=subprocess.run(['objdump','-D','-b','binary','-mi386','-Mintel','--adjust-vma=%#x'%a,f.name],capture_output=True,text=True).stdout; os.unlink(f.name)
    for l in o.splitlines():
        m=re.search(r'^\s*([0-9a-f]+):\t.*\t(call|jmp)\s+0x([0-9a-f]+)$',l)
        if m:
            t=int(m.group(3),16)
            if not (a<=t<end): edges.append((a,int(m.group(1),16),m.group(2),t))
inw=[e for e in edges if lo<=e[3]<hi]
fw=[e for e in inw if e[3]>e[0]]
print(f'window {lo:08x}..{hi:08x}: {len(win)} functions, {len(edges)} direct call/jmp edges leaving a function, {len(inw)} to a function in the window, {len(fw)} FORWARD (caller < callee)')
for a,s,k,t in fw: print(f'  FORWARD {a:08x} {starts[a]} +{s-a:x} {k} -> {t:08x} {starts.get(fn_of(t),"?")}{"" if t in starts else " (mid-function)"}')
if '-v' in sys.argv:
    for a in win:
        ins=sorted(set(e[3] for e in inw if e[0]==a)); outs=sorted(set(e[3] for e in edges if e[0]==a and not lo<=e[3]<hi))
        print(f'{a:08x}\t{starts[a]}\tin:{" ".join("%08x"%x for x in ins)}\tout:{" ".join("%08x"%x for x in outs)}')
