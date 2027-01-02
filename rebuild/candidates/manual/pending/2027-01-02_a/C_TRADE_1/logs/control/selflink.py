"""selflink.py : every test of the kit linked alone, without the unit's object: each has to fail to link, else the gate would run it without the unit"""
import os,sys; a=sys.argv; sys.argv=a[:1]; from runall import *; import subprocess
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
e=V.env(); V.use_toolset(''); w=K+'tx'; n=0
open(w+'/none.cpp','w').write('static int nothing;\n')
for r in open(K+'rows').read().split():
    t=text(r)[0]; open(w+'/t.cpp','w').write(V.vc71(t)); os.path.exists(w+'/t.exe') and os.remove(w+'/t.exe'); V.cl(['/nologo','/c','/Od','/W3','/Fo'+w+'/t.obj',w+'/t.cpp'],e); V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:'+w+'/t.exe',w+'/t.obj'],V.toolset_env(e))
    if os.path.exists(w+'/t.exe'): print(r,'LINKS ALONE'); n+=1
print(n,'of 51 link alone')
