"""rkfix.py KIT [BASEREF] : comments of the renamed rows. Base texts into r/KIT/txt/a, patched into txt/b; Leaf line = new name, the 'generated link-only stand-in' comment block goes;
hand lines r/KIT/cmt.tsv (row TAB old text TAB new text; '-' = delete the lines that hold the old text). Writes patch.final and cmt_left.txt (comments that still hold an identifier that the code lost)."""
import sys,os,re,subprocess,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; K=sys.argv[1]; REF=sys.argv[2] if len(sys.argv)>2 else 'origin/FullDecomp-C'; R=f'{S}/lanes/CB2/r/{K}'; T=R+'/txt'; G=S+'/wt_cb2_g'
if os.path.isdir(T): shutil.rmtree(T)
P=open(R+'/patch',encoding='utf-8',errors='surrogateescape').read(); F=sorted(set(re.findall(r'^--- a/(\S+)',P,re.M)))
NEWF=sorted(set(re.findall(r'^--- /dev/null\n\+\+\+ b/(\S+)',P,re.M)))
for f in F:
    b=subprocess.run(['git','-C',G,'show',REF+':'+f],capture_output=True,check=True).stdout
    for d in 'ab':
        q=f'{T}/{d}/{f}'; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(b)
os.makedirs(T+'/a',exist_ok=True); r=subprocess.run(['git','apply','-p1',R+'/patch'],cwd=T+'/b',capture_output=True,text=True,env=dict(os.environ,GIT_CEILING_DIRECTORIES=T)); 
if r.returncode: sys.exit('apply '+r.stderr[:500])
ren=dict(l.rstrip('\n').split('=',1) for l in open(R+'/ren.txt')); H=[]
if os.path.exists(R+'/cmt.tsv'): H=[l.rstrip('\n').split('\t') for l in open(R+'/cmt.tsv') if l.strip() and l[0]!='#']
used=set(); left=open(R+'/cmt_left.txt','w'); nl=nb=0
rd=lambda p:open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
def strip(t): return re.sub(r'//[^\n]*|/\*.*?\*/',' ',t,flags=re.S)
def cmts(t): return ' '.join(re.findall(r'//[^\n]*|/\*.*?\*/',t,flags=re.S))
def whole(r,old,new):   # new = the whole symbol (?..Z), present in the trial object of the row, and old is a part of it
    q=R+'/e/%s.obj'%r
    return re.fullmatch(r'\?\S+@\S*Z',new) is not None and new!=old and old!='' and old in new and os.path.exists(q) and new.encode()+b'\0' in open(q,'rb').read()
ID=re.compile(r'\b(?=\w*[A-Z_])\w{5,}')
for f in F+NEWF:
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f); a=m.group(1) if m else ''; q=f'{T}/b/{f}'; t=rd(q); o=rd(f'{T}/a/{f}') if f in F else ''; e='\r\n' if '\r\n' in t else '\n'
    if a in ren:
        L=t.split(e); out=[]; skip=False
        for l in L:
            if re.match(r'//\s*Leaf:',l):
                n='// Leaf: '+ren[a]
                if l!=n: nl+=1
                l=n
            if re.match(r'//\s*Name: .*generated link-only (stand-in|name)',l): skip=True; nb+=1; continue
            if skip and re.match(r'//   ',l): continue
            skip=False; out.append(l)
        t=e.join(out)
    elif o:   # own name unchanged: the Leaf line is HEAD's (R3's word replacement damaged some)
        x,y=re.findall(r'(?m)^// Leaf:[^\r\n]*',o),re.findall(r'(?m)^// Leaf:[^\r\n]*',t)
        r=re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f); r=r[1] if r else ''
        if len(x)==len(y)==1 and x!=y:
            if whole(r,x[0][8:].strip(),y[0][8:].strip()): print('Leaf line completed',r)   # 2026-12-30, 004e9813: HEAD's line is a cut form of the name that stands in the object of the row
            else: t=t.replace(y[0],x[0]); print('Leaf line of HEAD kept',r)
    if '; the class is the one of the shared header.' in t:   # R4's generated line: only true where the text includes the class's header
        lf=re.search(r'// Leaf: (\S+)',t); cl=[x for x in re.findall(r'\w+',lf.group(1).split('@@')[0]) if len(x)>2] if lf else []
        if not any('engine/%s.h'%x in t for x in cl): t=t.replace('; the class is the one of the shared header.','.')
    for h in H:
        if h[0]!=a: continue
        if h[1] not in t: print('HAND not found',h[:2]); continue
        used.add(tuple(h)); t=e.join(x for x in t.split(e) if h[1] not in x) if h[2]=='-' else t.replace(h[1],h[2])
    open(q,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
    gone=set(ID.findall(strip(o)))-set(ID.findall(strip(t)))
    for l in t.split(e):
        c=cmts(l)
        g=[x for x in ID.findall(c) if x in gone]
        if g or re.search(r'stand-in name|name is (made|descriptive|not)|named descriptive|not recoverable|unproven',c,re.I): print(a,','.join(sorted(set(g))),'|',l.strip()[:260],file=left)
d=subprocess.run(['git','diff','--no-index','--no-prefix','a','b'],cwd=T,capture_output=True).stdout.decode('utf-8','surrogateescape')
d=re.sub(r'^diff --git a/(\S+) b/(\S+)$',r'diff --git a/\1 b/\2',d,flags=re.M)
open(R+'/patch.final','w',encoding='utf-8',errors='surrogateescape').write(d)
left.close(); print('files',len(F)+len(NEWF),'leaf',nl,'stand-in blocks',nb,'hand',len(used),'of',len(H),'comments left',sum(1 for _ in open(R+'/cmt_left.txt')))
