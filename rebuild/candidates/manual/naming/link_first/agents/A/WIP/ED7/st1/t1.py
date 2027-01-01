"""t1.py ROW.. : stage test against the stage object as the gate runs it"""
import sys,os,glob,io; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V; from pathlib import Path
K=os.environ['L']+'/kit_C_STRONG_1'; w=Path(K+'/tw'); w.mkdir(exist_ok=True); V.use_toolset('')
for a in A:
    a,_,o=a.partition('='); t=open(glob.glob(K+'/st/rebuild/tests/00/*/*_%s_test.cpp'%a)[0]).read(); r=V.behaviour_of(t,a,(re.findall(r'(\w*%s\w*(?: PASS)|PASS_%s)'%(a,a),t) or ['?'])[-1],w,V.env(),o or K+'/st/on/%s.obj'%a); print(a,r)
    if r=='TCC_FAIL':
        x=V.cl(["/nologo","/c","/Od","/W3","/Fo"+str(w/'x.obj'),str(w/(a+'.test.cpp'))],V.env()); print('\n'.join(l[-230:] for l in x.stdout.split('\n') if 'error' in l)[:1800])
    if r=='LINK_FAIL':
        x=V.run_tool(V.VC/"bin"/"link.exe",["/nologo","/out:"+str(w/'x.exe'),o or K+'/st/on/%s.obj'%a,str(w/(a+'.t.obj'))],V.toolset_env(V.env())); print('\n'.join(l[:230] for l in x.stdout.split('\n') if 'error' in l)[:2500])
