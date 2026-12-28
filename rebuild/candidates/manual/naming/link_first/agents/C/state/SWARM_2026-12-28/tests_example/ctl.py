# ctl.py ROW.. : the row's own object with its test (must pass), then one error at a time in the row's text or in a shared header (the test must FAIL)
# ctl.txt: ROW | old | new      or   ROW @path/of/header.h | old | new   (\n, \| and \\ are escapes)
import os,sys,re,subprocess
from pathlib import Path
S=os.environ['S']; T=S+'/wt_cb2_h'; os.chdir(T); sys.path[:0]=[T+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
R=Path(S+'/lanes/CB2/r/C_NR407_3'); H=Path(S+'/swarm/state/C_NR407_3.work'); w=H/'em'; w.mkdir(exist_ok=True); e=V.env(); E={}
g=lambda s:s.replace('\\\\','\1').replace('\\|','|').replace('\\n','\n').replace('\1','\\')
if (H/'ctl.txt').exists():
    for l in (H/'ctl.txt').read_text().split('\n'):
        if l.strip(): a,x,y=l.split(' | '); a,_,h=a.partition(' @'); E.setdefault(a,[]).append((g(x),g(y),h))
def run(exe):
    try: r=subprocess.run([V.WINE,str(exe)],capture_output=True,text=True,errors='replace',env=e,timeout=20); return r.returncode,(r.stdout.strip().split('\n') or [''])[-1][:110]
    except subprocess.TimeoutExpired: return 'timeout',''
n=c=0
for a in a_[1:]:
    U=(R/'e'/(a+'.cpp')).read_text(encoding='latin-1'); base=None
    tc=w/(a+'.t.cpp'); to=w/(a+'.t.obj'); to.unlink(missing_ok=True); tc.write_text((R/'et'/(a+'.cpp')).read_text())
    q=V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/Od','/W3',f'/Fo{to}',str(tc)],V.toolset_env(e))
    if not to.exists(): print('TEST COMPILE',a,q.stdout[-1500:]); continue
    exe=w/(a+'.exe'); exe.unlink(missing_ok=True); l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{exe}',str(to)],V.toolset_env(e)); print('alone',a,'LINKS (wrong)' if exe.exists() else 'does not link, right')
    for x,y,h in [('','','')]+E.get(a,[]):
        ov=w/'inc'; [p.unlink() for p in ov.rglob('*.h')]; src=U
        if h:
            t=(Path(T)/'rebuild/include'/h).read_text(encoding='latin-1')
            if t.count(x)!=1: print('COUNT',a,h,repr(x),t.count(x)); continue
            (ov/h).parent.mkdir(parents=True,exist_ok=True); (ov/h).write_text(t.replace(x,y),encoding='latin-1')
        elif x:
            if U.count(x)!=1: print('COUNT',a,repr(x),U.count(x)); continue
            src=U.replace(x,y)
        cpp=w/(a+'.u.cpp'); obj=w/(a+'.u.obj'); [p.unlink(missing_ok=True) for p in (obj,exe)]; cpp.write_text(src,encoding='latin-1')
        os.environ['FABLE_HDR_OVERLAY']=str(ov) if h else ''
        r=subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',str(cpp),str(obj)]+(['-I'+str(ov)] if h else [])+['-I'+T+'/rebuild/include'],capture_output=True,text=True)
        if not obj.exists(): print('COMPILE',a,x[:50],(r.stdout+r.stderr)[-400:]); continue
        b=obj.read_bytes(); b=b[:4]+b[8:]
        if not x: base=b
        elif b==base: print('SAME OBJECT',a,h,repr(x[:60])); continue
        l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{exe}',str(obj),str(to)],V.toolset_env(e))
        z=run(exe) if exe.exists() else ('LINK',l.stdout[:2500]); good=z[0]==0
        if x: n+=1; c+=not good and z[0]!='LINK'
        print(('MISSED ' if good else 'caught ') if x else ('good ' if good else 'BAD TEST '),a,h,repr(x[:70]),z,flush=True)
        if not x and not good: break
print('CONTROLS',n,'caught',c)
