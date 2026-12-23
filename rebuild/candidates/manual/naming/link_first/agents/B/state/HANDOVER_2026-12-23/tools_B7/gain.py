# gain.py KDIR.. : pick-any copies a kit row gains (not defined in its HEAD object) of a landed self whose home emits it strong = strong-definition pre-check stop. Homes compiled from hw (KDIR/homes, KDIR/hh, KDIR/no)
import os,re,json,subprocess,sys
B='LANEROOT/p9_b7/'; P=json.load(open(B+'ktm/out/_work/head_pairs.json')); P=P.get('pairs',P); NA=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); H={}
for k,v in P.items():
    if k.endswith('#self') and v: H.setdefault(NA(v),set()).add(k[:-5])
def sel(o):
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; cur=num=None; S={}; D={}
    for l in t.split('\n'):
        l=l.strip()
        if l.startswith('Name: '): cur=l[6:]
        elif l.startswith('Section: '): num=l.split('(')[-1].rstrip(')')
        elif l.startswith('StorageClass: External') and num not in('0','-1'): D[cur]=num
        elif l.startswith('Selection: '): S[num]=l[11:].split()[0]
    return {s:S.get(n,'strong') for s,n in D.items()}
for K in sys.argv[1:]:
    A=[f[:8] for f in sorted(os.listdir(B+K+'/p')) if re.fullmatch(r'[0-9a-f]{8}\.cpp',f)]; HAND=[l.split('\t') for l in open(B+K+'/HAND.tsv').read().split('\n')[1:] if l]
    new={h[0]:h[2] for h in HAND if h[0]==h[3]}; n=0
    for a in A:
        F=sel(B+K+'/no/%s.obj'%a); G=sel(B+K+'/hh/%s.obj'%a)
        for s,k in F.items():
            if s in G or k!='Any': continue
            hs=(H.get(NA(s),set())-set(new))|{x for x,v in new.items() if NA(v)==NA(s)}
            for h in sorted(hs-{a}):
                o=B+K+('/no/%s.obj'%h if h in new else '/homes/%s.obj'%h)
                if not os.path.exists(o): subprocess.run(['bash',B+'k30x/one.sh',h,B+K+'/homes'],env=dict(os.environ,HW=B+'hw/'),capture_output=True)
                r=sel(o) if os.path.exists(o) else {}; q=[r[x] for x in r if NA(x)==NA(s)]
                if not q or q[0]!='Any': print(K,a,s[:110],'home',h,q[0] if q else '?'); n+=1
    print(K,len(A),'rows; strong homes gained:',n)
