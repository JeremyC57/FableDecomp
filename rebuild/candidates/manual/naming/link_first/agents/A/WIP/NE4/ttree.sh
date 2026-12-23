# ttest.sh ADDR... : (trial tree) compile and run the behaviour test as behaviour_of does, showing the compiler's and linker's words
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; export WINEPREFIX=$S/wine/prefix2; A=$L/$1; shift; export FABLE_ROOT=$A; cd $A
python3 - "$@" <<'P'
import os,sys,glob,subprocess,tempfile
from pathlib import Path
A=os.environ['FABLE_ROOT']; sys.path[:0]=[A+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
e=V.env()
for a in a_[1:]:
    d=Path(tempfile.mkdtemp(dir=os.environ['L'])); t=d/'t.cpp'; t.write_text(open(glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]).read()); o=d/'t.obj'; x=d/'t.exe'
    c=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%o,str(t)],e)
    if c.returncode: print(a,'TCC',''.join(l+'\n' for l in (c.stdout+c.stderr).splitlines() if 'error' in l)[:1800]); continue
    l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%x,str(o)],V.toolset_env(e))
    ob='%s/none/%s.n.obj'%(os.environ['L'],a)
    if l.returncode and os.path.exists(ob): l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%x,ob,str(o)],V.toolset_env(e)); a+=' (linked with the row object)'
    if l.returncode: print(a,'LINK',l.stdout[:1800]); continue
    r=subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=e,timeout=60); print(a,r.returncode,r.stdout.strip()[:300])
P
