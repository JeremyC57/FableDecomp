# fresh.py KIT.. : rows or headers of a kit whose file on origin/FullDecomp changed after my copy in KDIR/p (or headers.patch) was last written
import os,sys,subprocess,re
B='LANEROOT/p9_b7/'; W=os.environ['W']; g=lambda *a:subprocess.run(['git','-C',W]+list(a),capture_output=True,text=True).stdout
L={}
for l in g('log','--since=4 days ago','--format=@%ct','--name-only','origin/FullDecomp','--','rebuild/src/compiled','rebuild/tests','rebuild/include').split('\n'):
    if l.startswith('@'): t=int(l[1:])
    elif l and l not in L: L[l]=t
R={}
for f,t in L.items(): R.setdefault(re.sub(r'.*_([0-9a-f]{8}(?:_test)?)\.cpp$',r'\1',f),(f,t))
for k in sys.argv[1:]:
    n=0
    for x in sorted(os.listdir(B+k+'/p')):
        a=x[:-4]
        if a in R and R[a][1]>os.path.getmtime(B+k+'/p/'+x): n+=1; print(k,'CHANGED on FullDecomp after my copy:',a)
    p=B+k+'/headers.patch'
    if os.path.exists(p):
        for f in re.findall(r'(?m)^\+\+\+ b/(\S+)',open(p,errors='replace').read()):
            if f in L and L[f]>os.path.getmtime(p): print(k,'header changed since:',f)
    print(k,'changed rows',n)
