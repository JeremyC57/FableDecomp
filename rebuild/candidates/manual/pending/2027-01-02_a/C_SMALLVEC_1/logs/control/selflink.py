"""selflink.py : every test of C_USED_4 linked alone, without the row's object: each has to fail, else the gate would run it without the object"""
import os,sys,glob; W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_C_SMALLVEC_1/'; sys.argv=sys.argv[:1]; os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
e=V.env(); V.use_toolset(''); w=K+'tx'; os.makedirs(w,exist_ok=True); n=m=0
for p in sorted(glob.glob(K+'st/rebuild/tests/*/*/*.cpp')):
    open(w+'/t.cpp','w').write(V.vc71(open(p).read())); [os.remove(w+x) for x in('/t.obj','/t.exe') if os.path.exists(w+x)]
    V.cl(['/nologo','/c','/Od','/W3','/Fo'+w+'/t.obj',w+'/t.cpp'],e); V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:'+w+'/t.exe',w+'/t.obj'],V.toolset_env(e)); m+=1
    if os.path.exists(w+'/t.exe') or not os.path.exists(w+'/t.obj'): print(p[-20:],'LINKS ALONE or does not compile'); n+=1
print(n,'of',m,'link alone')
