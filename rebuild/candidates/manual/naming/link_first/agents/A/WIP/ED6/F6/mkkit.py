"""mkkit.py : stage w/USED6 and the inputs of C_USED_6 (kit_C_USED_6/)"""
import os,glob,subprocess,shutil
S=os.environ['S']; W=S+'/wt_ed2/'; st='w/USED6/'; D=S+'/lanes/ED2/kit_C_USED_6/'; shutil.rmtree(D,ignore_errors=True); shutil.rmtree(st,ignore_errors=True); os.makedirs(D+'extra')
R='0042aa29 0053da30 00540620 00559230 00559700 0055a890 0055ef00 0056f615 005791e5 00cd3f50'.split(); N='; no name of the row changes'
for a in R:
    q=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.strip(); os.makedirs(st+os.path.dirname(q),exist_ok=True); shutil.copy('w/F6/src/%s.cpp'%a,st+q)
    t=q.replace('src/compiled','tests').replace('.cpp','_test.cpp'); assert os.path.exists(W+t); os.makedirs(st+os.path.dirname(t),exist_ok=True)
    shutil.copy('w/F6/st/'+t,st+t)
open(st+'rows','w').write('\n'.join(R)+'\n')
M={a:'CCountedPointer<CAction>::DeleteData 0x00429F43 is only declared now, so the row stores the address of the one of Fable.exe'+N for a in R}
M['00cd3f50']='vector<CWideString> is the one of stlport/fable_containers.h now, whose operator= 0x00433DF0 and _M_insert_overflow 0x00412330 equal Fable.exe; the stand-in bodies are gone'+N
open(D+'C_USED_6.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); open(D+'HAND.tsv','w').close(); open(D+'MODEL.tsv','w').write('row\tedit\n'+''.join('%s\t%s\n'%x for x in sorted(M.items())))
assert not os.popen('git -C %s status --porcelain -- rebuild'%W).read().strip(); P=[]
for p in sorted(glob.glob(st+'rebuild/**/*.*',recursive=True)):
    if not os.path.isfile(p): continue
    q=p[len(st):]; r=subprocess.run(['git','diff','--no-index','--binary','--full-index','--',W+q,os.path.abspath(p)],capture_output=True).stdout; assert r,q
    P.append(r.replace(('a'+W+q).encode(),('a/'+q).encode()).replace(('b'+os.path.abspath(p)).encode(),('b/'+q).encode()))
open(D+'edits.patch','wb').write(b''.join(P)); print('files',len(P))
