import sys,os; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import subprocess
P={x[-12:-4]:x for x in open('w/J/cpps.txt').read().split()}; kit=set(open('w/V3/mine').read().split())|{'00c89be0'}
A=sorted(a for a in P if '00c89b00'<=a<'00ca5000' and a not in kit); new=set(open('w/V3/lib/rows').read().split()); todo=[a for a in A if a in new or not os.path.exists(S+'/lanes/LK2/lp5/obj/%s.obj'%a)]; print(len(A),'rows outside the kit,',len(todo),'to compile')
for a in todo:
    o='w/V3/lib/o/%s.obj'%a
    if os.path.exists(o): continue
    c=C()[a]; f=(c.get('CompilerFlags') or '').split(); env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],C32X_TOOLSET=c.get('Compiler') or '')
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',W+P[a],os.path.abspath(o)]+f,env=env,capture_output=True,text=True,stdin=subprocess.DEVNULL)
    if r.returncode: print(a,c.get('Status'),c.get('Grade'),(r.stdout+r.stderr)[-250:].replace('\n',' | '),flush=True)
print('DONE')
