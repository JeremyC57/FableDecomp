# apply.py : p/ onto the row files of W (tests too) 
import glob,os,subprocess
K='/opt/fable_lane/p9_b7/kfs/'; W=os.environ['W']; n=0
for p in sorted(glob.glob(K+'p/*.cpp')):
    b=os.path.basename(p)[:-4]; a=b[:8]; d=glob.glob(W+('/rebuild/tests/*/*/*_%s_test.cpp' if b.endswith('_test') else '/rebuild/src/compiled/*/*/*_%s.cpp')%a); assert len(d)==1,(b,d)
    t=open(p,encoding='utf-8',newline='').read(); open(d[0],'w',encoding='utf-8',newline='').write(t); n+=1
print('files',n)
r=None if not os.path.getsize(K+'headers.patch') else subprocess.run(['patch','-p1','-s','--no-backup-if-mismatch','-d',W,'-i',K+'headers.patch'],capture_output=True,text=True); assert r is None or r.returncode==0,r and r.stdout+r.stderr
print('headers ok')
