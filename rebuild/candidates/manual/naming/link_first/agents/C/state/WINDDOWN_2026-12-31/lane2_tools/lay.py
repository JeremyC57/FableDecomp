"""lay.py KIT SRC : lays the input SRC/{e,et,inc} into r/KIT. A file whose text is the same keeps its time stamp, so the trial objects stay fresh; a new or changed text is written (new time) and its objects are stale for copychk.sh.
Headers are compared in the form that rehd.sh leaves (pinassert.py runs on a copy first). Files that stand in r/KIT and not in SRC are named, never deleted. (main, 2026-12-30)"""
import sys,os,shutil,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K,I=sys.argv[1:3]; R=L+'r/'+K; X=L+'r/LAY_'+K
if not any(os.path.isdir(I+'/'+d) for d in ('e','inc','et')): sys.exit('LAY STOP %s has no e, et or inc'%I)
def files(d): return sorted(os.path.relpath(p+'/'+f,d) for p,_,fs in os.walk(d) for f in fs if f.endswith(('.cpp','.h')))
rd=lambda p:open(p,'rb').read()
shutil.rmtree(X,ignore_errors=True); os.makedirs(X)
if os.path.isdir(I+'/inc'):
    shutil.copytree(I+'/inc',X+'/inc'); o=subprocess.run([sys.executable,L+'tools/pinassert.py','LAY_'+K],cwd=S+'wt_coord',capture_output=True,text=True)
    if o.returncode: sys.exit('LAY STOP pinassert: '+o.stderr[-300:])
n=[0,0,0]
for d in ('e','et','inc'):
    s=X+'/inc' if d=='inc' else I+'/'+d
    if not os.path.isdir(s): continue
    a=files(s)
    for f in a:
        q=R+'/%s/%s'%(d,f)
        if os.path.exists(q) and rd(q)==rd(s+'/'+f): n[0]+=1; continue
        n[1+(not os.path.exists(q))]+=1; print('LAY','changed' if os.path.exists(q) else 'new',d+'/'+f); os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(rd(s+'/'+f))
    for f in sorted(set(files(R+'/'+d))-set(a)): print('LAY only in the work folder:',d+'/'+f)
shutil.rmtree(X); print('LAY %s same %d changed %d new %d'%(K,*n))
