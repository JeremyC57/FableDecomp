"""mkkit.py : stage w/USED5 and the inputs of C_USED_5 (kit_C_USED_5/)"""
import os,glob,subprocess,shutil
S=os.environ['S']; W=S+'/wt_ed2/'; st='w/USED5/'; D=S+'/lanes/ED2/kit_C_USED_5/'; shutil.rmtree(D,ignore_errors=True); shutil.rmtree(st,ignore_errors=True); os.makedirs(D+'extra')
R=['0059d270','0059ed42','0059fee3','005eeff2','00803d60']; N='; no name of the row changes'
for a in R:
    q=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.strip(); os.makedirs(st+os.path.dirname(q),exist_ok=True); shutil.copy('w/F5/src/%s.cpp'%a,st+q)
    t=q.replace('src/compiled','tests').replace('.cpp','_test.cpp'); assert os.path.exists(W+t); os.makedirs(st+os.path.dirname(t),exist_ok=True)
    if a!='00803d60': shutil.copy('w/F5/st/'+t,st+t)      # its test stays: the object cannot be linked to one (names of an unnamed namespace)
open(st+'rows','w').write('\n'.join(R)+'\n')
M={a:'~CAction 0x0053FD00 is only declared now, so the row calls the one of Fable.exe'+N for a in R[:4]}; M['00803d60']='the copy of CThingFilter_IsInFOV::operator() is equal to 0x006A7270 now'+N
open(D+'C_USED_5.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); open(D+'HAND.tsv','w').close(); open(D+'MODEL.tsv','w').write('row\tedit\n'+''.join('%s\t%s\n'%x for x in sorted(M.items())))
assert not os.popen('git -C %s status --porcelain -- rebuild'%W).read().strip(); P=[]
for p in sorted(glob.glob(st+'rebuild/**/*.*',recursive=True)):
    if not os.path.isfile(p): continue
    q=p[len(st):]; r=subprocess.run(['git','diff','--no-index','--binary','--full-index','--',W+q,os.path.abspath(p)],capture_output=True).stdout; assert r,q
    P.append(r.replace(('a'+W+q).encode(),('a/'+q).encode()).replace(('b'+os.path.abspath(p)).encode(),('b/'+q).encode()))
open(D+'edits.patch','wb').write(b''.join(P)); print('files',len(P))
