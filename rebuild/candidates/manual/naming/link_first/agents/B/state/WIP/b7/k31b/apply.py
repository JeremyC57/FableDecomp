# apply.py : p/ onto the row files of W (tests too) 
import glob,os,subprocess
REACHED='00c12d50 00c21f20 00c222b0 00c29ec0 00c29ee0 00c29f70 01211793'.split()   # reached by libpk/CSoundEventManager.h: HEAD's text, unedited, only so that the builder proves them
K='/opt/fable_lane/p9_b7/k31b/'; W=os.environ['W']; n=0
for a in REACHED: open(K+'p/%s.cpp'%a,'w',encoding='utf-8',newline='').write(open(glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='utf-8',newline='').read())
for p in sorted(glob.glob(K+'p/*.cpp')):
    b=os.path.basename(p)[:-4]; a=b[:8]; d=glob.glob(W+('/rebuild/tests/*/*/*_%s_test.cpp' if b.endswith('_test') else '/rebuild/src/compiled/*/*/*_%s.cpp')%a); assert len(d)==1,(b,d)
    t=open(p,encoding='utf-8',newline='').read(); open(d[0],'w',encoding='utf-8',newline='').write(t); n+=1
print('files',n)
r=subprocess.run(['patch','-p1','-s','-d',W,'-i',K+'headers.patch'],capture_output=True,text=True); assert r.returncode==0,r.stdout+r.stderr
print('headers ok')
import shutil; shutil.copy(K+'CObjectMap.h',W+'/rebuild/include/libpk/CObjectMap.h')
