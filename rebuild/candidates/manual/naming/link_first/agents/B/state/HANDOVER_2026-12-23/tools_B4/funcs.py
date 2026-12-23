"""funcs.py KDIR.. : landed rows outside the kit whose source includes a kit row's file (in-file include of ../src/compiled/...), from w2's origin/FullDecomp; those missing in OPTION_S.tsv"""
import subprocess,sys,re,os
B='LANEROOT/p9_b4/'
o=subprocess.run(['git','-C',B+'w2','--no-optional-locks','grep','-n','-E',r'^[ \t]*#[ \t]*include[ \t]*".*src/compiled/','refs/remotes/origin/FullDecomp','--','rebuild/src/compiled'],capture_output=True,text=True,errors='replace').stdout
I=[]
for l in o.splitlines():
    m=re.match(r'[^:]+:(rebuild/src/compiled/\S+?_([0-9a-f]{8})\.cpp):\d+:.*src/compiled/([^"]+?_([0-9a-f]{8})\.cpp)"',l)
    if m: I.append((m[2],m[4]))
print('include lines',len(I))
for k in sys.argv[1:]:
    rf=B+k+'/out/rows.txt'; rows=set(open(rf if os.path.exists(rf) else B+k+'/rows.txt').read().split()); d={}
    p=B+k+'/out/OPTION_S.tsv'; opt=set()
    if os.path.exists(p): opt={tuple(l.split('\t')[:2]) for l in open(p).read().splitlines()[1:]}
    par={a:b for a,b in I}; out=[]
    for a,b in I:
        if a in rows: continue
        x=b; ch=[b]
        while x in par and par[x] not in ch: x=par[x]; ch.append(x)
        if set(ch)&rows: out.append((a,b))
    od=set()
    for f in ('OWNER_DEFINERS.txt','DEFINERS.txt'):
        q=B+k+'/out/'+f
        if os.path.exists(q): od|=set(re.findall(r'\b0[01][0-9a-f]{6}\b',open(q).read()))
    print(k,'outside include rows',[(a,b,'in OPTION_S' if (a,b) in opt else 'MISSING') for a,b in sorted(out)],'| 012 rows in definers',sorted(x for x in od if x>'0120'))
