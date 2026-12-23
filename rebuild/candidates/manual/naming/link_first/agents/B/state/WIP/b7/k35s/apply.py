# apply.py : p/ onto the row files of W
import glob,os
K='/opt/fable_lane/p9_b7/k35s/'; W=os.environ['W']; n=0
for p in sorted(glob.glob(K+'p/*.cpp')):
    a=os.path.basename(p)[:8]; d=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(d)==1,(a,d)
    t=open(p,encoding='utf-8',newline='').read(); open(d[0],'w',encoding='utf-8',newline='').write(t); n+=1
r=__import__('subprocess').run(['git','-C',W,'apply',K+'headers.patch'],capture_output=True,text=True); assert r.returncode==0,r.stderr; print('files',n,'headers ok')
