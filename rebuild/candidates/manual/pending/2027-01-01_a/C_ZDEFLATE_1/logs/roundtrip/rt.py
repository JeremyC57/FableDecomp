"""rt.py OBJ.. : builds rt.c with the objects, runs it on the texts, compares the packed bytes with emu/ (Fable.exe's functions)"""
import sys,os,struct; AA=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0,os.environ['KEEP']); from lib7 import *; from texts import *
D=os.path.dirname(os.path.abspath(__file__)); os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
wk=D+'/w'; os.makedirs(wk,exist_ok=True); e=V.env(); V.use_toolset('')
if os.path.exists(wk+'/rt.exe'): os.remove(wk+'/rt.exe')
c=V.cl(['/nologo','/c','/Od','/W3','/Fo'+wk+'/rt.obj',D+'/rt.c'],e); print((c.stdout or '').strip()[-400:])
k=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:'+wk+'/rt.exe',wk+'/rt.obj']+AA,V.toolset_env(e)); 
if k.returncode: print(k.stdout[-3000:]); sys.exit(1)
with open(wk+'/in','wb') as f:
    for n,d in texts(): f.write(struct.pack('<I',len(d))+d)
r=subprocess.run(([V.WINE] if V.WINE else [])+[wk+'/rt.exe','in','out'],cwd=wk,capture_output=True,text=True,env=e); print(r.stdout.strip()[-600:],'exit',r.returncode)
b=open(wk+'/out','rb').read(); p=0; same=0; bad=[]; ty=collections.Counter()
for n,d in texts():
    for l in LEVELS:
        for f in(0,1,2):
            z,t=struct.unpack_from('<Ii',b,p); q=b[p+8:p+8+z]; p+=8+z; x=open(D+'/emu/%s_%d_%d.bin'%(n,l,f),'rb').read(); ty[t]+=1
            if x==q: same+=1
            else: bad.append((n,l,f,len(q),len(x)))
print('packed bytes equal to Fable.exe: %d of %d'%(same,same+len(bad)),bad[:5],'strm->data_type',dict(ty))
