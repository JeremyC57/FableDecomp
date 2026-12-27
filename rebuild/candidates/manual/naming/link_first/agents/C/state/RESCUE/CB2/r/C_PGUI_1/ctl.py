# ctl.py [ROW..] : controls. For every row the unit text with one or more errors in that function; the row's test must FAIL (not merely fail to link)
import os,sys,re,subprocess
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
R=Path(S+'/lanes/CB2/r/C_PGUI_1'); w=R/'em'; os.environ['FABLE_HDR_OVERLAY']=str(R/'inc'); e=V.env(); U=(R/'e/00438570.cpp').read_text(encoding='latin-1')
E=[('00437500','/ opening_time','/ closing_time'),('00437500','timer -= set.','timer -= 2 * set.'),('00437500','if (timer <= 0.0f)','if (timer < 0.0f)'),('00437500','else if (timer >= 1.0f)','else if (timer > 1.0f)'),
('00438020','i < text.GetLength() - 1)','i < text.GetLength())'),('00438020','LinesInText(1)','LinesInText(0)'),('00438020','FramesToShowFor(frames_to_show_for)','FramesToShowFor(number_of_characters_showing)'),
('004381b0','return Text.ToCharString().StartsWith(marker);','return !Text.ToCharString().StartsWith(marker);'),('004381b0','CCharString marker("(HC)");','CCharString marker("(H");'),
('00438570','    if (PGuiDef.IsNull())\n',''),('00438570','"PLAYER_GUI_PC"','"PLAYER_GUI"'),
('00438770','--FramesToShowFor;',''),('00438770','else if (NumberOfCharactersShowing > length)\n        NumberOfCharactersShowing = length;',''),('00438770','if (NumberOfCharactersShowing < 0)\n        NumberOfCharactersShowing = 0;\n    else ',''),
('004387f0','UpdateTimer(set, 0.5f, 0.5f, GuiMode, FadeInTimer);','UpdateTimer(set, 1.0f, 0.5f, GuiMode, FadeInTimer);'),('004387f0','if (PDrawQuestInfo->GuiMode != PLAYER_GUI_CLOSED)','if (true)'),('004387f0','if (PDrawQuestInfo->MiniMode)','if (true)'),('004387f0','PCrime->GuiMode, PCrime->FadeInTimer','PCrime->GuiMode, PMoney->FadeInTimer'),
('00438990','if (index >= 0 && (unsigned long)index < PeekGuiDef().AbilityButtons.size())\n        return','if (index >= 0 && (unsigned long)index <= PeekGuiDef().AbilityButtons.size())\n        return'),('00438990','return AbilityButtons[index];','return AbilityButtons[index + 1];'),
('00438a20','(unsigned long)index < PeekGuiDef().AbilityButtons.size())\n        AbilityButtons','(unsigned long)index <= PeekGuiDef().AbilityButtons.size())\n        AbilityButtons'),
('00438aa0','if (area.TLX < margin)\n','if (area.TLX > margin)\n'),('00438aa0','CMainGameComponent::GetConstantFPS() * PeekGuiDef()','25 * PeekGuiDef()'),('00438aa0','ScreenMessages.push_back(','ScreenMessages.push_front('),('00438aa0','CScreenMessage(formatted,','CScreenMessage(text,'),
('0043a080','if (!ForcedClosed)\n',''),('0043a080','            ClearGui();\n',''),('0043a080','if (hero && !hero->IsDead())','if (hero)'),('0043a080','GetFrame() - 1)','GetFrame())'),('0043a080','        OldDrawGui = DrawGui;\n',''),('0043a080','if (lines >= Peek','if (lines > Peek'),('0043a080','        PDrawDamage->Update();\n',''),
('0043a380','    PCrime->ValueInitialised = false;\n',''),('0043a380','QuickAccessButtonsAlpha.resize(PeekGuiDef().AbilityButtons.size(), 1.0f);',''),('0043a380','AbilityButtonsAlpha.resize(PeekGuiDef().AbilityButtons.size(), 1.0f);\n    Q','AbilityButtonsAlpha.resize(PeekGuiDef().AbilityButtons.size(), 0.5f);\n    Q'),('0043a380','    OldDrawGui = true;\n','')]
only=set(sys.argv[1:]); caught=n=0; tests={}
def run(exe):
    try: r=subprocess.run([V.WINE,str(exe)],capture_output=True,text=True,errors='replace',env=e,timeout=20); return r.returncode,r.stdout.strip().split('\n')[-1][:90]
    except subprocess.TimeoutExpired: return 'timeout',''
cpp=w/'u.cpp'; obj=w/'u.obj'; 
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
        exe=w/'u.exe'; exe.unlink(missing_ok=True); l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{exe}',str(obj),str(t)],V.toolset_env(e))
        res=run(exe) if exe.exists() else ('LINK',l.stdout[-200:]); good=res[0]==0
        if a: n+=1; caught+=not good and res[0]!='LINK'
        print(('MISSED ' if good else 'caught ') if a else ('good ' if good else 'BAD TEST '),b,repr(x[:60]),res,flush=True)
print('CONTROLS',n,'caught',caught)
