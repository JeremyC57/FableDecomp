"""edit_gui3.py : five more users of 0x013B8790 (main's completeness list)"""
exec(open(__import__('os').environ['KEEP']+'/VARS_1/edit_gui2.py').read().split("G='CTB")[0])
G='CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()'
ed('0077d3e0',('struct CSingletonTarget;\nextern CSingletonTarget* g_singleton_13b8790;\n',CT),('((CPlayerGui*)(g_singleton_13b8790))->Open();',G+'.Open();'))
ed('004a0220',('extern CPlayerGui* g_pPlayerGui;                        // 0x013B8790\n',CT),('g_pPlayerGui->',G+'.'))
ed('00646a46',('''struct CGameUI {
    unsigned char _pad[0x138];
    CFontBank*    Font;                                                 // +0x138
};
extern CGameUI* g_pGameUI;                                              // 0x013B8790

''',''),('#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF\n','#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF\n#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE\n#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER\n#define FABLE_RETAIL_CPLAYERGUI_MEMBERS\n#define FABLE_RETAIL_CPLAYERGUI_PEEKFONTBANK\n'),
 ('CFontBank* font = g_pGameUI->Font;','const CFontBank* font = &CPlayerGui::Get().PeekFontBank();'),
 ('((CPlayerGui*)g_pGameUI)->Draw2DText(textPos, text, *(CFontBank const*)font,','CPlayerGui::Get().Draw2DText(textPos, text, *font,'))
ed('0064f6dc',('extern PlayerGuiAlphaView*GlobalPlayerGui;','\n'+CT.rstrip('\n')),('GlobalPlayerGui->Alpha','reinterpret_cast<PlayerGuiAlphaView&>('+G+').Alpha'))
ed('0064f6dc',('// Leaf: DrawOracleSymbols\n','// Leaf: ?DrawOracleSymbols@DrawQuestNative@@QAEXABVCEnginePrimitivePrepareInfo@@@Z\n'))
cut('004a0220','class CCPPointerInfo { public:','class CPlayer {','#include "engine/CCountedPointer.h"\n')
cut('004a0220','template <class T> class CCountedPointer { public:','class CWorldMap {','')
ed('004a0220',('PAtmosProcessor.Clear();','PAtmosProcessor.ReleaseData();'))
def edf(p,x,y):
    t=open(p,encoding='utf-8',newline='').read(); n='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n'); assert t.count(x)==1,(p,x[:50],t.count(x)); open(p,'w',encoding='utf-8',newline='').write(t.replace(x,y).replace('\n',n))
edf('rebuild/include/engine/CPlayerGui.h','''public:
    void ForceOpen();
#endif
};
FABLE_STATIC_ASSERT_AT(291''','''public:
    void ForceOpen();
#endif
#ifdef FABLE_RETAIL_CPLAYERGUI_ADDSCRIPTSCREENTEXT_DECL
    // Opt-in (kit E4_VARS_1, row 0x00892810): Ego_r.pdb and FableWin.pdb
    // ?AddScriptScreenText@CPlayerGui@@QAEXABVCWideString@@ABVC2DVector@@ABVCRGBColour@@ABVCCharString@@@Z, landed at 0x0043A2A0. Declaration only.
public:
    void AddScriptScreenText(const CWideString& text, const C2DVector& position, const CRGBColour& colour, const CCharString& font_name);   // 0x0043A2A0
#endif
};
FABLE_STATIC_ASSERT_AT(291''')
cut('00892810','struct CSubtitleRenderer_Retail {','struct CMainGameComponent_Retail {\n    unsigned','''#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_ADDSCRIPTSCREENTEXT_DECL
'''+NOTE)
ed('00892810',('''    CGameUI_Retail* ui = g_pGameUI_013b8790;
    ui->ShowOnScreenMessage(text.ToWideString(), reinterpret_cast<long>(&position), reinterpret_cast<long>(&colour), reinterpret_cast<long>(&fontName));
''','''    CPlayerGui::Get().AddScriptScreenText(text.ToWideString(), position, colour, fontName);
'''),('the game UI call @ 0x0043A2A0 (labelled ShowOnScreenMessage_FormatDisplay)','CPlayerGui::AddScriptScreenText @ 0x0043A2A0'))
ed('00892810',('its stand-in callee keeps its HEAD spelling and takes the reference\'s address as the same 32-bit word it took before (same code).','its callee is CPlayerGui::AddScriptScreenText (Ego_r.pdb, FableWin.pdb).'))
TP='rebuild/tests/00/77/CTCHeroCentre_OnHeroCloseDoor_0077d3e0_test.cpp'
import glob; TP=glob.glob('rebuild/tests/*/*/*_0077d3e0_test.cpp')[0]
edf(TP,'''static CSingletonTarget g_target = {0};
CSingletonTarget* g_singleton_13b8790 = &g_target;

class CPlayerGui {
public:
    void Open();
};
''','''class CPlayerGui {
public:
    void Open();
    int called;
};
// The row reads the player GUI through CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass (0x013B8790): the test owns that static.
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
static CPlayerGui* MakeGui() { CPlayerGui* gui = new CPlayerGui; gui->called = 0; return gui; }
static CPlayerGui& g_target = *MakeGui();
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass(&g_target);
''')
edf(TP,'''    CSingletonTarget* self = (CSingletonTarget*)this; (void)self;
    self->called++;
''','''    called++;
''')
edf(TP,'struct CSingletonTarget { int called; };\n\n','')
ed('00646a46',('CGameUI::Draw2DText','CPlayerGui::Draw2DText'),('CGameUI Font +0x138 (the landed DrawStatBox model)','CPlayerGui PFont +0x138 (PeekFontBank, engine/CPlayerGui.h)'))
ed('004a0220',('// g_pPlayerGui (0x013B8790)->','// the CPlayerGui singleton (0x013B8790)->'))
