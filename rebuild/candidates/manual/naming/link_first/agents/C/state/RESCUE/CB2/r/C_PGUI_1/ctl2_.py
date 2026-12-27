# ctl.py [ROW..] : controls. For every row the unit text with one or more errors in that function; the row's test must FAIL (not merely fail to link)
import os,sys,re,subprocess
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
R=Path(S+'/lanes/CB2/r/C_PGUI_1'); w=R/'em'; os.environ['FABLE_HDR_OVERLAY']=str(R/'inc'); e=V.env(); U=(R/'e/00438570.cpp').read_text(encoding='latin-1')
E=[('0043a080','message = ScreenMessages.erase(message);','++message;'),
('0043a080','message = ScreenMessages.erase(message);','{ void* block = message._M_node; message = ScreenMessages.erase(message); free(block); }'),
('0043a080','text = ScriptScreenText.erase(text);','++text;'),
('0043a080','text = ScriptScreenText.erase(text);','{ void* block = text._M_node; text = ScriptScreenText.erase(text); free(block); }'),
('00438aa0','CFontBank* font = PFontManager->GetFont(PeekGuiDef().ScreenMessageFont).Data;','static CCountedPointer<CFontBank> kept; CCountedPointer<CFontBank> p = PFontManager->GetFont(PeekGuiDef().ScreenMessageFont); CFontBank* font = p.Data; ++*(long*)p.Info;'),
('00438aa0','CFontBank* font = PFontManager->GetFont(PeekGuiDef().ScreenMessageFont).Data;','CFontBank* font; void* block; { CCountedPointer<CFontBank> p = PFontManager->GetFont(PeekGuiDef().ScreenMessageFont); font = p.Data; block = p.Info; } ::operator delete(block);')]
only=set(sys.argv[1:]); caught=n=0; tests={}
def run(exe):
    try: r=subprocess.run([V.WINE,str(exe)],capture_output=True,text=True,errors='replace',env=e,timeout=20); return r.returncode,r.stdout.strip().split('\n')[-1][:90]
    except subprocess.TimeoutExpired: return 'timeout',''
cpp=w/'v.cpp'; obj=w/'v.obj'; 
for a,x,y in [(None,'','')]+E:
    if only and a and a not in only: continue
    assert not a or U.count(x)==1,(a,x,U.count(x))
    cpp.write_text(U.replace(x,y) if a else U,encoding='latin-1'); obj.unlink(missing_ok=True)
    r=subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',str(cpp),str(obj),'-I'+str(R/'inc'),'-I'+W+'/rebuild/include'],capture_output=True,text=True)
    if not obj.exists(): print('COMPILE',a,x[:50],(r.stdout+r.stderr)[-300:]); continue
    for b in ([a] if a else sorted({q[0] for q in E if not only or q[0] in only})):
        t=tests.get(b)
        if not t:
            t=tests[b]=w/(b+'.t.obj'); c=w/(b+'.t.cpp'); c.write_text((R/'et'/(b+'.cpp')).read_text()); V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/Od','/W3',f'/Fo{t}',str(c)],V.toolset_env(e))
        exe=w/'v.exe'; exe.unlink(missing_ok=True); l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{exe}',str(obj),str(t)],V.toolset_env(e))
        res=run(exe) if exe.exists() else ('LINK',l.stdout[-200:]); good=res[0]==0
        if a: n+=1; caught+=not good and res[0]!='LINK'
        print(('MISSED ' if good else 'caught ') if a else ('good ' if good else 'BAD TEST '),b,repr(x[:60]),res,flush=True)
print('CONTROLS',n,'caught',caught)
