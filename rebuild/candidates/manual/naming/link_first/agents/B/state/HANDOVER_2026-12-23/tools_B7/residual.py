# residual.py KDIR.. : gate step 3b before a build. For every name that a kit retires (HAND.tsv old != new, own names): (a) landed objects outside the kit that still
# refer to it (orphan cache, U lines), (b) the gate's own text search (Class::member in landed sources and tests outside the kit), (c) table lines at HEAD.
import os,re,subprocess,sys,csv
B='LANEROOT/p9_b7/'; S='LANEROOT/'; W=os.environ['W']
NA=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); newest={}
for e in os.scandir(S+'orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in newest or m>newest[a][0]: newest[a]=(m,e.path)
O={}
for k in sys.argv[1:]:
    K=B+k+'/'; A=set(open(K+'A.txt').read().split())
    for l in open(K+'HAND.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3 and q[0]==q[3] and q[1]!=q[2]: O.setdefault(NA(q[1]),[]).append((k,q[0],q[1],A))
R={}
for a,(m,p) in newest.items():
    for l in open(p,encoding='utf-8',errors='replace'):
        c,_,s=l.rstrip('\n').partition('\t')
        if c=='U' and NA(s) in O: R.setdefault(NA(s),set()).add(a)
tab={}
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: tab.setdefault(NA(q[0]),[]).append(q[1:3])
bad=0
def scan(old):
    dm=(subprocess.run(['llvm-undname',old],capture_output=True,text=True).stdout.strip().splitlines() or [old])[-1]
    m=re.search(r'(\w+)::(~?\w+)\(',dm) or re.search(r'(\w+)::(\w+)$',dm); pat=r'\b%s::%s\b'%(m[1],m[2]) if m else re.escape(old)
    r=subprocess.run(['git','-C',W,'grep','-lE',pat,'HEAD','--','rebuild/src/compiled','rebuild/tests'],capture_output=True,text=True).stdout.split(); return r
for s,v in sorted(O.items()):
    for k,t,old,A in v:
        ref=sorted(R.get(s,set())-A); left=[q for q in tab.get(s,[]) if q[0].lower()==t]
        hit=[os.path.basename(h) for h in scan(old) if re.search(r'([0-9a-f]{8})(_test)?\.cpp$',h) and re.search(r'([0-9a-f]{8})(_test)?\.cpp$',h)[1] not in A]
        if ref or hit: bad+=1; print('STOP' if ref and left else 'LOOK',k,t,old[:110],'| objects',ref[:8],'| text',hit[:6],'| table lines',len(left))
print('residual:',sum(len(v) for v in O.values()),'retired own names,',bad,'lines')
