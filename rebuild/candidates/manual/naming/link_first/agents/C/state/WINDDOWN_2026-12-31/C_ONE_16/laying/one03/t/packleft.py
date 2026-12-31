"""packleft.py FOLDER: rows of a draft folder that the packer of the build would leave out ("pick-any copy ... is new under its name", "second target"): copies in the drafts whose bytes differ from the home and
which HEAD's object of the same row does not have under that name, and hand lines whose address is no target in the row. Exit 1 when there is one. Run by mkkit.sh before anything is written."""
import os,sys,subprocess,json,glob
sys.path.insert(0,os.environ['L']+'/t')
from neqx import read
F=sys.argv[1].rstrip('/'); L=os.environ['L']; rows=open(F+'/all.lst').read().split()
o=subprocess.run(['python3',F+'/copies.py']+rows,capture_output=True,text=True,stdin=subprocess.DEVNULL); bad=0
if o.returncode: print(o.stderr[-600:]); sys.exit(1)
PR=json.load(open(max(glob.glob(L+'/out/*/_work/head_pairs.json')+glob.glob(L+'/pm/head_pairs.json'),key=os.path.getmtime)))['pairs']
HD=[x.rstrip('\n').split('\t') for x in open(F+'/handrun.out')] if os.path.exists(F+'/handrun.out') else []
BD=[x.rstrip('\n').split('\t') for x in open(os.environ['W']+'/rebuild/oracles/reloc_bindings.tsv',encoding='latin-1') if x.count('\t')>1]
def retired(a,n,q):
    """respell_batch.py retired_copy: every row that gives (name, address) at HEAD respells it in this folder, and nothing refers to the copy"""
    import re
    m=re.search(r"\[\('([0-9a-f]{8})'",' '.join(q)); 
    if len(n)>=110:   # copies.py cuts names at 110: the full one from the object, when there is one only
        f={y[0] for y in read(F+'/obj/%s.obj'%a)[1] if y[0].startswith(n) and y[2]>0}; n=f.pop() if len(f)==1 else ''
    if not m or not n: return False
    t=m[1]; giv={r for r,v in PR.items() if not r.endswith('#self') and [n,t] in [list(x) for x in v]}|{x[2] for x in BD if x[0]==n and x[1]==t}
    done={h[0] for h in HD if len(h)>3 and h[1]==n and h[3]==t and h[2]!=n}
    if not giv or giv-done: print('   binders that stay',n[:80],t,sorted(giv-done)); return False
    sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
    from respell_batch import self_contained
    u=self_contained(F+'/obj/%s.obj'%a,n)
    if u: print('   copy counts:',u,n[:80],a); return False
    return True
K=next((os.path.basename(os.path.dirname(f)) for f in glob.glob(L+'/k/*/folder.txt') if open(f).read().strip()==os.path.basename(F) and os.path.exists(os.path.dirname(f)+'/harm/DIFFCOPY_REF.tsv')),'')
HARM={(q[1],q[2]) for q in (x.rstrip('\n').split('\t') for x in open(L+'/k/%s/harm/DIFFCOPY_REF.tsv'%K)) if len(q)>3} if K else set()   # proof lines: b3.sh gives the folder to the builder (--harmless), whose harmless_copy.py judges them
for l in o.stdout.splitlines():
    if 'COPY DIFFERS' not in l: continue
    q=l.split(); a,n=q[0],q[3]
    if n.startswith('_$E'): continue   # initialisers of statics: a name per file
    p=F+'/obj_old/%s.obj'%a; old=False
    if os.path.exists(p):
        S,Y=read(p); old=any((y[0]==n or len(n)==110 and y[0].startswith(n)) and y[2]>0 for y in Y)   # copies.py cuts names at 110
    if old: print('HEAD debt',l[:200])
    elif any(r==a and (s==n or len(n)==110 and s.startswith(n)) for r,s in HARM): print('PROOF LINE',l[:200])
    elif retired(a,n,q): print('NAME LEAVES',l[:200])
    else: bad+=1; print('LEFT OUT',l[:200])
if os.path.exists(F+'/handrun.out'):
    h=subprocess.run(['python3',L+'/v12/one03/t/handtgt.py',F+'/handrun.out'],capture_output=True,text=True).stdout.splitlines()
    for l in h:
        if l.startswith('NOT A TARGET') and l.split()[3] in rows: bad+=1; print(l)
import struct,re
for a in rows:
    if not os.path.exists(F+'/obj/%s.obj'%a): bad+=1; print('NO OBJECT',a)
def algn(p,leaf):   # alignment of the section that holds the function
    b=open(p,'rb').read(); ns,=struct.unpack_from('<H',b,2); so,n=struct.unpack_from('<II',b,8); st=so+18*n
    i=0
    while i<n:
        q=b[so+18*i:so+18*i+18]; nm=q[:8]; nm=(b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0] if nm[:4]==b'\0'*4 else nm.rstrip(b'\0')).decode('latin-1')
        sec,=struct.unpack('<h',q[12:14])
        if nm==leaf and sec>0: return 1<<(((struct.unpack_from('<I',b,20+struct.unpack_from('<H',b,16)[0]+40*(sec-1)+36)[0]>>20)&15)-1)
        i+=1+q[17]
self_=dict((l.split('\t')[0],l.split('\t')[1]) for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv',encoding='latin-1') if l.count('\t')>1)
for a in rows:
    t=open(F+'/src/%s.cpp'%a,encoding='latin-1').read(); m=re.search(r'^// Leaf: *(\S+)',t,re.M); po,pn=F+'/obj_old/%s.obj'%a,F+'/obj/%s.obj'%a
    if not (m and os.path.exists(po) and os.path.exists(pn)): continue
    y=algn(pn,m[1]); x=algn(po,self_.get(a,'')) or algn(po,m[1])
    if x and y and x!=y and (y==16)!=(int(a,16)%16==0): 
        g=lambda f: subprocess.run(['git','-C',os.environ['W'],'show',os.environ.get('BASEREF','origin/FullDecomp-C')+':'+f],capture_output=True).stdout
        D=os.environ['S']+'/cb1tmp/ss'; os.makedirs(D,exist_ok=True)
        for f in ('rebuild/oracles/size_stretch.tsv','rebuild/manifest/functions.tsv','tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/size_stretch.py'): open(D+'/'+os.path.basename(f),'wb').write(g(f))
        r=subprocess.run(['python3',D+'/size_stretch.py','check',os.environ['FABLE_EXE'],D+'/functions.tsv',D+'/size_stretch.tsv','0x'+a.upper(),m[1]],capture_output=True,text=True)
        if r.returncode==0: continue   # the line stands at HEAD
        asked=os.path.exists(F+'/align_asked.lst') and a in open(F+'/align_asked.lst').read().split()   # main has asked A for the line
        bad+=not asked; print('LINE ASKED' if asked else 'LEFT OUT',a,'section alignment',x,'->',y,'|',' '.join((r.stdout or r.stderr).split())[:300])
for a in rows:   # respell_batch.py _flagstrip: the // Flags: line must hold flags or `none`
    m=re.search(r'^// Flags:[ \t]*(.*?)[ \t]*$',open(F+'/src/%s.cpp'%a,encoding='latin-1').read(),re.M)
    if m and [x for x in m[1].split() if not x.startswith('/') and x not in ('none','(none)')]: bad+=1; print('LEFT OUT',a,'the // Flags: line is no flag line:',m[1][:80])
print('packleft %d rows, %d would be left out'%(len(rows),bad)); sys.exit(1 if bad else 0)
