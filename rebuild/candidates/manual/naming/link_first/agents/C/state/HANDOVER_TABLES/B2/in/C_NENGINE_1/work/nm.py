# nm.py [h|n] : every relocation of each row's own function and of its used copies: does the name in our object equal the one name of that address (kit's Leaf, else HEAD's Leaf / self_symbols)? own name against the kit
import sys,re,os,glob,struct
S='SCRATCH';L=S+'/lanes/CB3/';X=L+'ne1/';H=S+'/wt_cb3_t/';sys.path.insert(0,L+'in/C_NEWROWS_1/control');sys.dont_write_bytecode=True
import fill_bytes as F
w=sys.argv[1] if len(sys.argv)>1 else 'n';only=sys.argv[2:]
rows=[f[:8] for f in sorted(os.listdir(X+'src'))]
exe=S+'/dl/game/Fable The Lost Chapters/Fable.exe'
home={}
for l in open(H+'rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1:home[q[0]]=q[1]
import subprocess
LF=X+'leafs.tsv'
if not os.path.exists(LF):
    o=open(LF,'w')
    for l in subprocess.run(['grep','-rnoP',r'^// Leaf: *\K\S+','--include=*.cpp','rebuild/src/compiled'],cwd=H,capture_output=True,text=True,errors='replace').stdout.split('\n'):
        m=re.match(r'.*_([0-9a-f]{8})\.cpp:\d+:(\S+)',l)
        if m:o.write(m[1]+'\t'+m[2]+'\n')
    o.close()
for l in open(LF):
    q=l.rstrip('\n').split('\t')
    if len(q[1])>=len(home.get(q[0],'')):home[q[0]]=q[1]
sd={'h':'head','n':'src'}[w]
def leaf(r):
    m=re.search(r'^// Leaf: *(\S+)',open(X+sd+'/%s.cpp'%r,errors='replace').read(),re.M);return m[1] if m else None
kit={r:leaf(r) for r in rows}
for r in rows:
    if kit[r]:home[r]=kit[r]
bind={}
for l in open(H+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1:bind.setdefault(q[0],set()).add(q[1].lower())
from capstone import *
for r in rows:
    if only and r not in only:continue
    if not kit[r]:print(r,'NO LEAF');continue
    if not os.path.exists(X+'obj/%s/%s.obj'%(w,r)):print(r,'no object');continue
    d,sec,sy=F.read(X+'obj/%s/%s.obj'%(w,r));c=[x for x in sy.values() if x[0]==kit[r] and x[2]>0] or [x for x in sy.values() if x[2]>0 and x[0].startswith(kit[r])]
    if c and c[0][0]!=kit[r]:print(r,'SHORT LEAF',kit[r][:80],'->',c[0][0][:300])
    if not c:print(r,'leaf not in object',kit[r][:100]);continue
    h=sec[c[0][2]-1];R=F.retail(exe,r,h[3])
    for k in range(h[7]):
        p,y,ty=struct.unpack_from('<IIH',d,h[5]+10*k);n=sy[y][0];v=struct.unpack_from('<i',R,p)[0];ad=struct.unpack_from('<i',d,h[4]+p)[0]
        t=(int(r,16)+p+4+v if ty==0x14 else v-ad)&0xffffffff;t='%08x'%t
        if n[:1]=='$' or n.startswith(('__real@','??_C@')):continue
        hn=home.get(t)
        if hn is None:
            if t in bind.get(n,()):continue
            print(r,'+%x'%p,t,'no row there, our name',n[:200],'(not bound)')
        elif hn and hn!=n and not n.startswith(hn):print(r,'+%x'%p,t,'\n     ours',n[-260:],'\n     home',hn[-260:])
