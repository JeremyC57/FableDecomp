"""edit_gui.py : rows that read the player GUI's singleton (0x013B8790) and the quest manager's (0x013B89FC)"""
exec(open(__import__('os').environ['KEEP']+'/VARS_1/edit_engine.py').read().split('ENV=')[0])
INC='#include "engine/CTBaseSingletonNoDefaultAlloc.h"\n'
G='CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()'
N='   // 0x013B8790 = CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass (Ego_r.pdb, FableWin.pdb)\n'
I=INC.rstrip('\n')+N
ed('0047db73',('struct GlobalGui {\n};\nextern GlobalGui* g_pGlobalGui;  // ds:0x13b8790\n',I) if False else ('extern GlobalGui* g_pGlobalGui;  // ds:0x13b8790\n',I),('reinterpret_cast<CPlayerGui*>(g_pGlobalGui)->',G+'.'))
ed('0048f1f4',('struct CPlayerGui {  ','class CPlayerGui { public:  '),('extern CPlayerGui* g_pGameUI;                         // 0x013B8790\n',I),('    g_pGameUI->',  '    '+G+'.'))
ed('0048f230',('extern CGameUI* g_pGameUI;                                   // 0x013B8790\n',I),('reinterpret_cast<CPlayerGui*>(g_pGameUI)->',G+'.'),('(g_pGameUI 0x013B8790)','(the player GUI singleton 0x013B8790)'))
ed('008918c0',('extern CGameUI_Retail* g_pGameUI_013b8790;      // 0x013B8790\n',I),('((CPlayerGui*)g_pGameUI_013b8790)->',G+'.'))
ed('00891c30',('''struct QuestMgr;
''',''),('''struct GameObj;
extern GameObj* g_gameObj;
''','''#include "engine/CCountedPointer.h"
class CPlayerGui { public:
    unsigned char _pad000[0x1c8];
    CCountedPointer<NPlayerGui::CDrawQuestInfo> PDrawQuestInfo;   // +0x1C8
    NPlayerGui::CDrawQuestInfo& GetQuestInfo() { return *PDrawQuestInfo; }   // FableWin.pdb ?GetQuestInfo@CPlayerGui@@QAEAAVCDrawQuestInfo@NPlayerGui@@XZ
};
'''+I),('    reinterpret_cast<NPlayerGui::CDrawQuestInfo*>(*(QuestMgr**)((char*)g_gameObj + 0x1c8))->Clear();','    '+G+'.GetQuestInfo().Clear();'))
ed('00892050',('struct CHud;\nextern CHud* g_hud;\n',I),('((CPlayerGui*)g_hud)->',G+'.'))
ed('008922c0',('struct Inner { void SetMode(bool, const CCharString&); };\nextern Inner* g_cutscene;\n',''),('class CSubtitleRenderer { public: void SetCutsceneActionMode(bool, CCharString const&); };\n','class CSubtitleRenderer { public: void SetCutsceneActionMode(bool, CCharString const&); };\n#include "engine/CPlayerGui.h"   // SubtitleRenderer +0x18\n'+I),
 ('reinterpret_cast<CSubtitleRenderer*>(((Inner*)((char*)g_cutscene + 0x18)))->','reinterpret_cast<CSubtitleRenderer*>('+G+'.SubtitleRenderer)->'))
ed('008a8440',('struct HeroPerceptionManager;\nextern HeroPerceptionManager* g_HeroPerceptionManager; //013B8790 (the player GUI; the global keeps its landed spelling)\n',I),('reinterpret_cast<CPlayerGui*>(g_HeroPerceptionManager)->',G+'.'))
ed('00645f2e',('''struct CGameUI {
    unsigned char _pad00[0x2A0];
    float         m_globalAlpha;                  // +0x2A0
};
extern CGameUI* g_pGameUI;                         // 0x013B8790

''',''),
 ('class CPlayerGui { public: void Draw2DText(C2DVector const&, CWideString const&, CFontBank const&, CRGBColour const&, float, EEngine2DLayer, bool); };\n','class CPlayerGui { public: void Draw2DText(C2DVector const&, CWideString const&, CFontBank const&, CRGBColour const&, float, EEngine2DLayer, bool);\n    unsigned char _pad00[0x2A0];\n    float         Alpha;                          // +0x2A0\n};\n'+I),
 ('g_pGameUI->m_globalAlpha',G+'.Alpha'),('reinterpret_cast<CPlayerGui*>(g_pGameUI)->',G+'.'),('CGameUI::Draw2DText @','CPlayerGui::Draw2DText @'),('Global: the game UI singleton pointer @','Global: the player GUI singleton @'))
ed('00646010',('struct CPlayerGui {\n','class CPlayerGui { public:\n'),('extern CPlayerGui* g_pGameUI;                                              // 0x013B8790\n',I),('CPlayerGui* gameUI = g_pGameUI;','CPlayerGui* gameUI = &'+G+';'))
for a,m in (('00891940','Name'),('00891a00','Text')):
    ed(a,('return *PDrawQuestInfo.Data;','return *PDrawQuestInfo;'),('extern CPlayerGui* g_pPlayerGui;                    // 0x013B8790\n',I),('g_pPlayerGui->',G+'.'))
for a in ('008929d0','00892a80'): ed(a,('extern CPlayerGui* g_pPlayerGui;                        // 0x013B8790\n',I),('g_pPlayerGui->',G+'.'))
ed('0089d600',('struct CPlayerGuiCalls_Retail {\n    unsigned char _pad[0x18];','class CPlayerGui { public:\n    unsigned char _pad[0x18];'),('extern CPlayerGuiCalls_Retail* g_pPlayerGui;       // 0x013B8790\n',I),('    g_pPlayerGui->','    '+G+'.'),('(g_pPlayerGui @ 0x013B8790, member at +0x18)','(the player GUI singleton @ 0x013B8790, member at +0x18)'))
ed('0089eec0',('extern CPlayerGui* g_pPlayerGui;                   // 0x013B8790\n',''),('#include "engine/CCountedPointer.h"\n','#include "engine/CCountedPointer.h"\n'+I),('g_pPlayerGui->',G+'.'))
for a in ('005eadc0','005eaf30'): ed(a,('struct CSubtitleOwner { unsigned char _pad[0x18]; CSubtitleRenderer Renderer; };\nextern CSubtitleOwner* g_pSubtitleOwner;                       // 0x013B8790\n','class CPlayerGui { public: unsigned char _pad[0x18]; CSubtitleRenderer SubtitleRenderer; };   // +0x18\n'+I),('g_pSubtitleOwner->Renderer.',G+'.SubtitleRenderer.'))
ed('00645ce9',('struct CGameUI { unsigned char _pad[0x138]; CFontBank* Font; };        // +0x138\nextern CGameUI* g_pGameUI;                                              // 0x013B8790\n',''),
  ('CFontBank* font = g_pGameUI->Font;','const CFontBank* font = &CPlayerGui::Get().PeekFontBank();'))
ed('00892d80',('struct CQuestManager_Retail {\n};\nextern CQuestManager_Retail* g_pQuestManager;       // 0x013B89FC\n',''),
 ('class CQuestManager { public: bool IsCreatureGenerationEnabled() const; };\n','class CQuestManager { public: bool IsCreatureGenerationEnabled() const; };\n'+INC.rstrip('\n')+'   // 0x013B89FC = CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass (Ego_r.pdb, FableWin.pdb)\n'),
 ('reinterpret_cast<const CQuestManager*>(g_pQuestManager)->','CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().'))
ed('00892d80',("""template<class T> class CCountedPointer { public:
    T* Data;
    CCountedPointer(const CCountedPointer& other) : Data(other.Data) { if (Data) ++Data->m_refCount; }
    ~CCountedPointer() { if (Data && --Data->m_refCount == 0) Data->DeleteThis(); }
    T* operator->() const { return Data; }
    bool IsNull() const { return Data == 0; }
};
""",""),("    CCountedPointer<CRegionDef_Retail> m_pDef;      // +0x24\n","    CRegionDef_Retail* m_pDef;                      // +0x24 (one word: a counted def pointer)\n"))
ed('00645ce9',('#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF\n','#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF\n#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE\n#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER\n#define FABLE_RETAIL_CPLAYERGUI_MEMBERS\n#define FABLE_RETAIL_CPLAYERGUI_PEEKFONTBANK\n'))
