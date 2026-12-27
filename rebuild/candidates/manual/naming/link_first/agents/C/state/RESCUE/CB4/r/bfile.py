# bfile.py BKIT OUTDIR [ROW...]: files of B's hand-over patch, applied to the base the README names is not needed when the pre-image blob still exists: pre-image from git (index line) + hunks by `git apply` in a scratch dir
import re,subprocess,sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; B=S+'wt_coord/rebuild/candidates/manual/naming/link_first/agents/B/state/HANDOVER_2026-12-23/'
k,out=sys.argv[1:3]; want=sys.argv[3:]; os.makedirs(out,exist_ok=True)
import tempfile,shutil
for d in re.split(r'(?m)^(?=diff --git)',open(B+k+'/edits.patch').read()):
    m=re.search(r'^diff --git a/(\S+)',d)
    if not m: continue
    p=m[1]; r=re.search(r'_([0-9a-f]{8})\.cpp$',p); key=r[1] if r else os.path.basename(p)
    if want and key not in want: continue
    i=re.search(r'^index ([0-9a-f]+)\.\.([0-9a-f]+)',d,re.M); new='new file mode' in d
    h=subprocess.run(['git','rev-parse','HEAD:'+p],capture_output=True,text=True).stdout.strip()
    same=h.startswith(i[1])
    t=tempfile.mkdtemp(dir=S+'lanes/CB4/q'); f=os.path.join(t,p); os.makedirs(os.path.dirname(f),exist_ok=True)
    if not new:
        b=subprocess.run(['git','cat-file','blob',i[1]],capture_output=True)
        if b.returncode: print(key,'NO PREIMAGE'); shutil.rmtree(t); continue
        open(f,'wb').write(b.stdout)
    a=subprocess.run(['git','apply','--unsafe-paths','--directory='+t,'-'],input=d,text=True,capture_output=True,cwd=t)
    if a.returncode:
        a=subprocess.run(['patch','-p1','-s'],input=d,text=True,capture_output=True,cwd=t)
    o=os.path.join(out,(r[1]+'.cpp') if r else key); shutil.copy(f,o); print(key,'HEAD==pre' if same else 'HEAD CHANGED' if not new else 'NEW FILE',a.returncode,a.stderr[:100]); shutil.rmtree(t)
