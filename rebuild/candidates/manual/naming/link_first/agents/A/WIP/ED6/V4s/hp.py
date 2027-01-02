"""hp.py: every row that reads libpk/PKCBufferedReader.h, compiled with the header of the head and with the new one (everything else the same); objects compared whole but for the time stamp"""
import sys,os,subprocess,time,shutil; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
R=os.path.abspath('w/V4/snap'); H=R+'/rebuild/include/libpk/PKCBufferedReader.h'; P={x[-12:-4]:x for x in open('w/J/cpps_now.txt').read().split()}; CAT=C(); CC=R+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
V=[open(W+'rebuild/include/libpk/PKCBufferedReader.h','rb').read(),open('w/V4/inc/rebuild/include/libpk/PKCBufferedReader.h','rb').read()]; assert V[0]!=V[1]; T=os.path.abspath('w/V4/hp_tmp'); os.makedirs(T,exist_ok=True); out=open('w/V4/header_proof.tsv','w'); print('row','object with the old and the new header','size',sep='\t',file=out); t0=time.time(); n=0
for i,a in enumerate(open('w/V4/readers').read().split()):
    c=CAT[a]; env=dict(os.environ,FABLE_ROOT=R,FABLE_REPO=R,C32X_TOOLSET=c.get('Compiler') or ''); B=[]
    for k in (0,1):
        open(H,'wb').write(V[k]); o=T+'/%s_x.obj'%a; r=subprocess.run(['nice','-n','15','python3','-I','-B',CC,R+'/'+P[a],o]+(c.get('CompilerFlags') or '').split(),env=env,capture_output=True,text=True,errors='replace',stdin=subprocess.DEVNULL)
        if r.returncode: B.append(('FAIL',r.stdout[-200:])); continue
        b=open(o,'rb').read(); B.append(b[:4]+b[8:]); os.unlink(o)
    same=B[0]==B[1] and isinstance(B[0],bytes); n+=same; print(a,'same' if same else 'DIFFERENT',len(B[0]) if isinstance(B[0],bytes) else B[0],sep='\t',file=out,flush=True)
    if i%200==199: print(i+1,n,int(time.time()-t0),'s',flush=True)
open(H,'wb').write(V[1]); print('DONE',i+1,'same',n,int(time.time()-t0),'s')
