"""edit_gui2.py : after edit_gui.py; four rows go from a row-local CPlayerGui to the shared engine/CPlayerGui.h"""
import re
exec(open(__import__('os').environ['KEEP']+'/VARS_1/edit_engine.py').read().split('ENV=')[0])
CT='#include "engine/CTBaseSingletonNoDefaultAlloc.h"   // 0x013B8790 = CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass (Ego_r.pdb, FableWin.pdb)\n'
NOTE='#include "engine/CPlayerGui.h"   // Get() reads CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass 0x013B8790 (Ego_r.pdb, FableWin.pdb)\n'
def cut(a,start,end,new):
    p=path(a); t=open(p,encoding='utf-8',newline='').read(); n='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
    i=t.index(start); j=t.index(end,i); t=t[:i]+new+t[j:]
    open(p,'w',encoding='utf-8',newline='').write(t.replace('\n',n))
G='CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()'
cut('00891c30','#include "engine/CCountedPointer.h"\n','\nvoid CGameScriptInterface','''#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
'''+NOTE)
ed('00891c30',(G,'CPlayerGui::Get()'))
cut('0089d600','class CSubtitleRenderer { public:','struct CMainGameComponent_Retail','''#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER_CUTSCENE
'''+NOTE)
ed('0089d600',(G+'.m_subtitles.SetAsInCutscene','CPlayerGui::Get().GetSubtitleRenderer().SetAsInCutscene'),(G+'.m_inCutscene = flag;','CPlayerGui::Get().GetSubtitleRenderer().SetCutsceneAsSkippable(flag);'))
for a in ('005eadc0','005eaf30'):
    cut(a,'class CCharString { public:','struct CGameEventData','''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT
'''+('#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT_CHAR\n' if a=='005eadc0' else '')+NOTE)
    ed(a,('class CPlayerGui { public: unsigned char _pad[0x18]; CSubtitleRenderer SubtitleRenderer; };   // +0x18\n',''),(CT,''),
     ('#define CWideString CWideStringHdr   // the row keeps its own model below\n#define CCharString CCharStringHdr\n',''),('#undef CWideString\n#undef CCharString\n',''),
     (G+'.SubtitleRenderer.SetText','CPlayerGui::Get().GetSubtitleRenderer().SetText'))
ed('0047db73',('struct GlobalGui {\n};\n\n',''),('// SavedConfirmed @ 0x0047db73','// Leaf: ?SavedConfirmed@@YIXXZ\n// SavedConfirmed @ 0x0047db73'),
 ('//       g_pGlobalGui->Notify();         ; mov ecx,ds:0x13b8790; call c5','//       CPlayerGui singleton->ToggleLiveGui();   ; mov ecx,ds:0x13b8790; call c5'),
 ('The later callees (Wrapper::Check 0x0040DCE0,\n//   D::Do 0x00410DE0, GlobalGui::Notify 0x00438310 on 0x013B8790) are still the row\'s stand-ins; was','Was'))
TP='rebuild/tests/00/47/global_SavedConfirmed_0047db73_test.cpp'
t=open(TP,encoding='utf-8',newline='').read(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
for x,y in ((' D / GlobalGui are the row\'s own remaining stand-ins (unchanged doubles).',''),('struct GlobalGui {\n};\n',''),
 ('class CPlayerGui { public: void ToggleLiveGui(); };\n\nGlobalGui* g_pGlobalGui;\n','''class CPlayerGui { public: void ToggleLiveGui(); };
// The row reads the player GUI through CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass (0x013B8790): the test owns that static.
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass(new CPlayerGui);
'''),('    static GlobalGui theGui;\n    g_pGlobalGui = &theGui;\n','')):
    assert t.count(x)==1,x[:50]; t=t.replace(x,y)
open(TP,'w',encoding='utf-8',newline='').write(t.replace('\n','\r\n') if crlf else t)
