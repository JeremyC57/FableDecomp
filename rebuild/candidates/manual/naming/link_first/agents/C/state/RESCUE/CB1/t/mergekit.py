"""mergekit.py KIT OUTDIR [BASEKIT...]: three-way merge of a kit's old patch onto origin/FullDecomp-C with the patches of BASEKITs (in landing order) on top.
OUTDIR/ours = head + base kits (only the kit's files), OUTDIR/new = merged files; prints per file: same, merged, CONFLICT, gone. Reads the base text from the blob ids in the patch."""
import os,sys,re,subprocess,shutil
L=os.environ['L']; K,O=sys.argv[1:3]; B=sys.argv[3:]; R='/home/user/FableDecomp'
P=lambda k:L+'/k/%s.patch'%k
def git(*a,**k): return subprocess.run(['git','-C',R,*a],capture_output=True,**k)
def parts(k):
    t=open(P(k),errors='surrogateescape').read(); d={}
    for p in re.split(r'(?m)^(?=diff --git )',t):
        m=re.match(r'diff --git a/(\S+) b/(\S+)',p)
        if m: d[m[2]]=p
    return d
def wr(p,b):
    os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'wb').write(b)
def ap(root,text):
    f=O+'/x.patch'; open(f,'w',errors='surrogateescape').write(text)
    r=subprocess.run(['git','apply','--unsafe-paths','--ignore-whitespace','-p1','--directory='+root,f],capture_output=True,text=True,cwd='/'); return r.returncode,r.stderr
shutil.rmtree(O,ignore_errors=True); os.makedirs(O)
kp=parts(K); n={}
for f in kp:
    g=git('show',os.environ.get('BASEREF','origin/FullDecomp-C')+':'+f)
    if not g.returncode: wr(O+'/ours/'+f,g.stdout.replace(b'\r\n',b'\n'))
for b in B:
    for f,p in parts(b).items():
        if f in kp:
            r,e=ap(O.lstrip('/')+'/ours',p)
            if r: print('BASE_FAIL',b,f,e[:200])
for f,p in kp.items():
    m=re.search(r'(?m)^index ([0-9a-f]+)\.\.([0-9a-f]+)',p); s='?'
    if '\nnew file mode' in p: base=b''
    else:
        g=git('cat-file','blob',m[1]) if m else None
        if not g or g.returncode: s='NO_BASE_BLOB'; print(s,f); n[s]=n.get(s,0)+1; continue
        base=g.stdout.replace(b'\r\n',b'\n')
    if base: wr(O+'/base/'+f,base)
    if base: wr(O+'/th/'+f,base)
    r,e=ap(O.lstrip('/')+'/th',p)
    if r: print('PATCH_FAIL',f,e[:200]); n['PATCH_FAIL']=n.get('PATCH_FAIL',0)+1; continue
    th=O+'/th/'+f; ou=O+'/ours/'+f; ne=O+'/new/'+f; os.makedirs(os.path.dirname(ne),exist_ok=True)
    if not os.path.exists(ou): s='new' if not base else 'GONE_AT_HEAD'; shutil.copy(th,ne)
    elif not base: s='ADD_BUT_EXISTS'; shutil.copy(th,ne)
    else:
        o=open(ou,'rb').read(); shutil.copy(ou,ne)
        if o==base: s='same'; shutil.copy(th,ne)
        else:
            c=subprocess.run(['git','merge-file','-L','HEAD','-L','base','-L',K,ne,O+'/base/'+f,th]).returncode
            s='merged' if c==0 else 'CONFLICT'
    n[s]=n.get(s,0)+1
    if s not in('same','new'): print(s,f)
print(n)
