#!/usr/bin/env python3
# Use: python3 strongpre.py TREE NEWOBJ_DIR HEADOBJ_DIR WORK_DIR [HAND.tsv]   (before a build; about 1 s per home it has to compile)
# TREE = your own FullDecomp clone (read only); NEWOBJ_DIR/<addr>.obj = the trial object of each kit row, HEADOBJ_DIR/<addr>.obj = the object of the row at HEAD;
# WORK_DIR = an own folder for the compiled homes; HAND.tsv = owner, old, new, target (for the kit's new own names; without it the kit rows keep their HEAD names).
# Prints every pick-any copy that a row gains (its HEAD object does not define it) of a landed row's own name whose home object emits it strong: the strong-definition
# pre-check of the gate stops on such a line. Exceptions that are not a stop: a thin row whose landed parent file already holds the copy at HEAD (compare with the parent).
# "?" = the home object could not be made or does not hold the name: look by hand. Exit 1 when a line was printed. This check does not replace the gate step.
import os,re,glob,subprocess,sys
T,NEW,OLD,WK=[os.path.abspath(x) for x in sys.argv[1:5]]; hand=sys.argv[5] if len(sys.argv)>5 else None; os.makedirs(WK,exist_ok=True)
NA=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); H={}
for l in open(T+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0]): H.setdefault(NA(q[1]),set()).add(q[0])
for l in subprocess.run(['git','-C',T,'grep','-oE','^// Leaf:[[:space:]]*[?@_][^[:space:]]+','--','rebuild/src/compiled'],capture_output=True,text=True,errors='replace').stdout.split('\n'):   # a landed row's Leaf line is its own name too (as in the gate step)
    m=re.match(r'\S*_([0-9a-f]{8})\.cpp:// Leaf:\s*(\S+)$',l)
    if m: H.setdefault(NA(m[2]),set()).add(m[1])
cat=open(T+'/rebuild/build_candidates.ps1',encoding='utf-8-sig',errors='replace').read()
def flags(a):
    i=cat.lower().find("address = '%s'"%a); m=re.search(r"CompilerFlags = '([^']*)'",cat[i:i+1500].split('\n    }')[0]) if i>=0 else None
    return [x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')]
def home(a):
    o=WK+'/%s.obj'%a; f=glob.glob(T+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)
    if not os.path.exists(o) and len(f)==1:
        subprocess.run(['nice','-n','10','python3','-I',T+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',os.path.relpath(f[0],T),o]+flags(a),cwd=T,env=dict(os.environ,FABLE_ROOT=T),capture_output=True,timeout=100)
    return o
def sel(o):   # external definitions -> selection of their section
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; cur=num=None; S={}; D={}
    for l in t.split('\n'):
        l=l.strip()
        if l.startswith('Name: '): cur=l[6:]
        elif l.startswith('Section: '): num=l.split('(')[-1].rstrip(')')
        elif l.startswith('StorageClass: External') and num not in('0','-1'): D[cur]=num
        elif l.startswith('Selection: '): S[num]=l[11:].split()[0]
    return {s:S.get(n,'strong') for s,n in D.items()}
A=sorted(f[:8] for f in os.listdir(NEW) if re.fullmatch(r'[0-9a-f]{8}\.obj',f)); own={}
for l in (open(hand).read().split('\n')[1:] if hand else []):
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3]: own[q[0]]=q[2]
n=0
for a in A:
    if not os.path.exists(OLD+'/%s.obj'%a): print('NO HEAD OBJECT',a); n+=1; continue
    F=sel(NEW+'/%s.obj'%a); G=sel(OLD+'/%s.obj'%a)
    for s,k in F.items():
        if s in G or k!='Any': continue
        for h in sorted(((H.get(NA(s),set())-set(own))|{x for x,v in own.items() if NA(v)==NA(s)})-{a}):
            o=NEW+'/%s.obj'%h if h in A else home(h); r=sel(o) if os.path.exists(o) else {}; q=[r[x] for x in r if NA(x)==NA(s)]
            if not q or q[0]!='Any': print(a,'gains',s[:140],'; home',h,'strong' if q else '?'); n+=1
print('strongpre:',len(A),'rows,',n,'lines'); sys.exit(1 if n else 0)
