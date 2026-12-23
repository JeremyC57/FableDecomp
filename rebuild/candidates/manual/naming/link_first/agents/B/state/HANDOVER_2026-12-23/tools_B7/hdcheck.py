# hdcheck.py KDIR [new]: KDIR/hd/<a>.head.cpp (and the HEAD test of an edited test) against origin/FullDecomp; prints rows whose HEAD text changed
import subprocess,os,sys,re
B='LANEROOT/p9_b7/'; K=B+sys.argv[1]+'/'; W=B+'wt2'
L=subprocess.run(['git','-C',W,'ls-tree','-r','--name-only','origin/FullDecomp','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'); F={l[-12:-4]:l for l in L if l.endswith('.cpp')}
A=sorted({f[:8] for f in os.listdir(K+'p') if re.match('[0-9a-f]{8}',f)}); n=0
for a in A:
    if a not in F: print('no HEAD file',a); continue
    t=subprocess.run(['git','-C',W,'show','origin/FullDecomp:'+F[a]],capture_output=True).stdout; p=K+'hd/%s.head.cpp'%a
    o=open(p,'rb').read() if os.path.exists(p) else None
    if o!=t: n+=1; print('CHANGED' if o is not None else 'no hd',a); open(p,'wb').write(t) if len(sys.argv)>2 else None
print(len(A),'rows,',n,'changed')
