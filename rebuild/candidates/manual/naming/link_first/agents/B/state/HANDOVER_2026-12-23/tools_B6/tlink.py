"""tlink.py KDIR ADDR.. : (env3, after pretest.py KDIR) print the linker errors or the exit code of a row's test"""
import sys,os,re,subprocess,glob
from pathlib import Path
B='LANEROOT/p9_b6'; W=os.environ['W']; K=os.path.abspath(sys.argv[1]); A=sys.argv[2:]; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; sys.argv=['x']
import verify_and_land as V
D=B+'/w2/fk/codex_review/kits/PRE_'+os.path.basename(K)+'/stage/rebuild'; e=V.env()
for a in A:
    w=Path(B+'/w2/tl/'+a); w.mkdir(parents=True,exist_ok=True)
    s=glob.glob(f'{D}/src/compiled/*/*/*_{a}.cpp')[0]; t=(glob.glob(f'{D}/tests/*/*/*_{a}_test.cpp') or glob.glob(f'{W}/rebuild/tests/*/*/*_{a}_test.cpp'))[0]
    txt=re.sub(r'#include "\.\./src/compiled/(\S+)"',lambda m:'#include "Z:'+(D+'/src/compiled/'+m[1] if os.path.exists(D+'/src/compiled/'+m[1]) else W+'/rebuild/src/compiled/'+m[1])+'"',open(t).read())
    st=re.sub(r'#include "((?:\.\./)*)(\d\d/\d\d/\S+)"',lambda m:'#include "Z:'+(D+'/src/compiled/'+m[2] if os.path.exists(D+'/src/compiled/'+m[2]) else W+'/rebuild/src/compiled/'+m[2])+'"',open(s).read())
    (w/'t.cpp').write_text(txt); (w/'s.cpp').write_text(V.vc71(st)); exe=w/'t.exe'; exe.unlink(missing_ok=True)
    c1=V.cl(['/nologo','/c','/Od','/W3','/Fo'+str(w/'t.obj'),str(w/'t.cpp')],e); c2=V.cl(['/nologo','/c']+V.BASE_FLAGS+['/Fo'+str(w/'s.obj'),str(w/'s.cpp')],e)
    for tag,objs in (('alone',['t.obj']),('with row',['s.obj','t.obj'])):
        l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{exe}']+[str(w/o) for o in objs],V.toolset_env(e))
        print(a,tag,'link',l.returncode); print('\n'.join(x[:260] for x in (l.stdout or '').splitlines() if 'error' in x)[:1800])
        if l.returncode==0 and exe.exists():
            r=subprocess.run(([V.WINE] if V.WINE else [])+[str(exe)],capture_output=True,text=True,errors='replace',env=e); print(a,'exit',r.returncode,(r.stdout or '')[-200:]); break
