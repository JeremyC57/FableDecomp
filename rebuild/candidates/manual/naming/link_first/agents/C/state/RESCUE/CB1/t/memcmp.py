"""memcmp.py FOLDER: every member with a written offset (`name; // +0xNN`) in the local classes of the landed text of the rows of v12/FOLDER, against the
same offset of the shared header (the offsetof asserts, draft headers first) and of Ego_r.pdb (struct_layouts_egor.tsv). One line for each class, offset and name."""
import os,re,sys,glob,collections
L=os.environ['L'];S=os.environ['S'];F=sys.argv[1];H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/'; I=L+'/v12/%s/inc/'%F
P=collections.defaultdict(dict)
for l in open(S+'/wt_coord/ghidra_out/struct_layouts_egor.tsv',encoding='latin-1'):
    q=l.rstrip('\n').split('\t')
    if len(q)==5 and q[0]!='@STRUCT' and q[2].isdigit(): P[q[0]].setdefault(int(q[2]),q[4]+' : '+q[3])
A=collections.defaultdict(dict)
for f in glob.glob(H+'include/engine/*.h')+glob.glob(I+'engine/*.h'):
    t=open(f,encoding='latin-1').read()
    for c,m,o in re.findall(r'offsetof\s*\(\s*([\w:]+)\s*,\s*([\w.\[\]]+)\s*\)\s*==\s*(0x[0-9a-fA-F]+|\d+)',t): A[c.split('::')[-1]].setdefault(int(o,0),set()).add(m)
R=collections.defaultdict(list)
for a in open(L+'/v12/%s/all.lst'%F).read().split():
    f=glob.glob(H+'src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))
    if not f: print('no landed text',a); continue
    c=None
    for l in open(f[0],encoding='latin-1'):
        m=re.match(r'\s*(?:class|struct)\s+(\w+)[^;]*(\{|$)',l)
        if m: c=m[1]
        m=re.search(r'(\w+)(?:\[[^\]]*\])?\s*;\s*//\s*(?:retail\s*)?\+\s*(0x[0-9a-fA-F]+)',l)
        if m and c and not re.match(r'_?_?pad',m[1]): R[c,int(m[2],16),m[1]].append(a)
n=collections.Counter(); M=collections.defaultdict(list)
for (c,o,m),r in sorted(R.items()):
    h=A.get(c,{}).get(o,set()); p=P.get(c,{}).get(o,''); ok='same' if m in h or (not h and p.split(' : ')[0]==m) else 'DIFF' if h or p else 'none'
    q=[x for x,y in P.get(c,{}).items() if y.split(' : ')[0]==m]
    if ok!='same' and q: ok='moved'; M[c].append((o,q[0],m))
    n[ok]+=1
    if ok=='moved': continue
    if ok!='same': print(ok,c,hex(o),m,'| header:',','.join(sorted(h)) or '-','| Ego_r.pdb at the offset:',p or '-','|',len(r),r[0])
print(dict(n))

for c,v in M.items():
    v.sort(); w=[x[1] for x in v]; print('moved',c,len(v),'members, order as in Ego_r.pdb' if w==sorted(w) else 'ORDER DIFFERS','shifts',sorted({x[1]-x[0] for x in v}))
