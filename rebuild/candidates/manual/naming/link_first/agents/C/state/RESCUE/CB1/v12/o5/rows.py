def ggw(a,f,c,vt,b,whose):
    w(a,f"""// {c}::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x{vt}
// Leaf: ??_G{c}@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {b}.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Thin row of 0x{f.upper()}: VC7.1 writes the deleting destructor beside the class table, and {whose} file holds the table.
#include "../src/compiled/{f[:2]}/{f[2:4]}/{path(f)}"
""")
_ID=None
IM=B+'#define FABLE_RETAIL_CWIDESTRING\n#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_CTCINGAMEMENU\n#define FABLE_RETAIL_CTCINGAMEMENU_LIFETIME\n#include "fable_string.h"\n#include "engine/ETCInterfaceType.h"\n#include "stlport/fable_containers.h"\n'
c=h='CTCInGameMenu'; v='01236804'
w('0047df8a','''// CTCInGameMenu::CTCInGameMenu(CThing&) -- the component of a thing: the menu is closed, five primitives, nothing to load or save
// Leaf: ??0CTCInGameMenu@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047DF8A, 245 bytes, `ret 4`, compiled for size. Class table: 0x01236804 (RTTI .?AVCTCInGameMenu@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, vector<CEnginePrimitiveHandle>::vector(n) 0x00485D30, map<CWideString, bool>::map 0x00486055, CTCBase::AddToGlobalTCs 0x00686ED0.
'''+IM.replace(B,B+'#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS\n',1)+'''#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCInGameMenu.h"

extern template std::vector<CEnginePrimitiveHandle>::vector(unsigned int);   // 0x00485D30, called out of line

CTCInGameMenu::CTCInGameMenu(CThing& thing)
    : CTCBase(thing), InGameMenuOpen(false), ActiveScreen(SCREEN_IN_GAME_MENU), ItemCount(0), ItemHighlightIndex(0), ItemTopIndex(0), PrimitiveHandles(5), LoadGameIndex(-1),
      CurStartPauseTime(0.0), AccumulativePausedTime(0.0), LastRenderTime(0.0), OpenInventory(false), m_pOKDialog(0), PVideoOptionsNotAcceptedDialog(0),
      PVideoOptionsChangedDialog(0), SaveGameToLoad(-1), VideoChangesTimer(-1.0), SaveGameIndex(-1), FramesToWaitToSave(-1), PSaveInProgress(0), PMousePointer(0), PYesNo(0)
{
    AddToGlobalTCs();
}
''')
ggw('004861c3','0047e07f',c,v,'28 bytes, `ret 4`, compiled for size',"the destructor's"); alloc('004d559d',c,'0047df8a',h,d=IM)
itype('0048616c',c,v,'TCI_IN_GAME_MENU',6,h,d=IM)
w('00486172','''// CTCInGameMenu::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCInGameMenu@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00486172, 23 bytes, `ret 4`, slot 22 of the class table 0x01236804. The text is made here, without a call of StatGetClassTypeName.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
'''+IM+'''#include "engine/CTCInGameMenu.h"
#pragma optimize("s", on)

CCharString CTCInGameMenu::GetClassTypeName() const
{
    return CCharString("CTCInGameMenu", -1);
}
''')
w('0047e07f','''// CTCInGameMenu::~CTCInGameMenu() -- deletes the components, drops the dialogs and clears the state of the user interface
// Leaf: ??1CTCInGameMenu@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047E07F, 263 bytes, compiled for size.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
'''+IM.replace(B,B+'#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE\n#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE\n#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE\n#define FABLE_RETAIL_CLIST\n#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT\n',1)+'''#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCInGameMenu.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"

extern template std::vector<CWideString>::~vector();              // 0x00412130, called out of line
extern template std::vector<CCharString>::~vector();              // 0x00414EA0
extern template std::vector<CEnginePrimitiveHandle>::~vector();   // 0x00440C40

CTCInGameMenu::~CTCInGameMenu()
{
    RemoveFromGlobalTCs();
    for (unsigned long i = 0; i < Components.size(); ++i)
        delete Components[i];
    Components.clear();
    PVideoOptionsNotAcceptedDialog = 0;
    PVideoOptionsChangedDialog = 0;
    NUISystem::CManager::GetInstance()->ClearObservers();
    NUISystem::CManager::GetInstance()->ClearActionParams();
    NUISystem::CList::GetPreviousSelected().clear();
    NUISystem::CManager::GetInstance()->ClearBastardChild();
}
''')
c=h='CTCQuestCompletionUI'; v='0125589C'
QM=''.join('#define FABLE_RETAIL_'+x+'\n' for x in 'CCHARSTRING CWIDESTRING CTCBASE CTHING CINTELLIGENTPOINTER DEF_CLASS_BASE CDEFSTRINGTABLE CRESOURCELIST CQUESTMANAGER STLP_VECTOR STLP_LIST STLP_MAP CTCQUESTCOMPLETIONUI_DRAW CTCQUESTCOMPLETIONUI_DESCRIPTION CTCQUESTCOMPLETIONUI_ACTIVATEREAL CTCQUESTCOMPLETIONUI_GLOBALUPDATE CTCQUESTCOMPLETIONUI_VSLOTS CTCQUESTCOMPLETIONUI_LIFETIME'.split())+'#include "fable_string.h"\n#include "engine/ETCInterfaceType.h"\n'
w('005e4030','''// CTCQuestCompletionUI::CTCQuestCompletionUI(CThing&) -- the component of a thing: closed, no quest, no texts; the hero may be sent to the guild
// Leaf: ??0CTCQuestCompletionUI@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E4030, 420 bytes, `ret 4`. Class table: 0x0125589C (RTTI .?AVCTCQuestCompletionUI@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, malloc 0x00BFEA0E (the list and the three maps), CWideString() 0x0099AED0, CCharString() 0x0099E4B0, CTCBase::AddToGlobalTCs 0x00686ED0.
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
'''+QM+'''#include "engine/CTCQuestCompletionUI.h"

CTCQuestCompletionUI::CTCQuestCompletionUI(CThing& thing)
    : CTCBase(thing), Active(false), ReallyActive(false), Quitting(false), WaitingForRegionLoad(false), WaitingForPlayerControl(false), Frame(0), FrameStartedBoastProcessing(-1),
      RenderedObjectDef(0), LastRenderTime(0.0), GoldReward(0), RenownReward(0), TargetGoldGained(0), InitialGold(0), TargetExperienceGained(0), InitialExperience(0),
      TargetRenownGained(0), InitialRenown(0), ExperienceGainedDisplayed(0.0f), RenownGainedDisplayed(0.0f), GoldGainedDisplayed(0.0f), PRenownText(0), PGoldText(0),
      PExperienceText(0), AccumFadeTime(0.0f), PFrame(0), PBlack(0), QuittingFadeOut(false), QuestCardDef(0), ExperienceCountingSound(0), GoldCountingSound(0),
      RenownCountingSound(0), CanTeleportToGuildMember(true)
{
    AddToGlobalTCs();
}
''')
ggw('005e9800','005e4030',c,v,'30 bytes, `ret 4`',"the constructor's"); alloc('004d62ed',c,'005e4030',h,d=QM)
w('005e9720','''// CTCQuestCompletionUI::GetInterfaceType() const -- TCI_QUEST_COMPLETION_UI (252)
// Leaf: ?GetInterfaceType@CTCQuestCompletionUI@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9720, 6 bytes, slot 21 of the class table 0x0125589C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
'''+QM+'''#include "engine/CTCQuestCompletionUI.h"

ETCInterfaceType CTCQuestCompletionUI::GetInterfaceType() const
{
    return TCI_QUEST_COMPLETION_UI;
}
''')
w('005e9730','''// CTCQuestCompletionUI::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCQuestCompletionUI@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9730, 25 bytes, `ret 4`, slot 22 of the class table 0x0125589C. StatGetClassTypeName stands expanded in it.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CCharString::CCharString(const char*, long) 0x0099EBF0.
'''+QM+'''#include "engine/CTCQuestCompletionUI.h"

CCharString CTCQuestCompletionUI::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
''')
w('005e41e0','''// CTCQuestCompletionUI::~CTCQuestCompletionUI() -- closes the screen: the overlay and the components go, the 3D scene is drawn again, the user interface is cleared, the player's GUI opens
// Leaf: ??1CTCQuestCompletionUI@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E41E0, 587 bytes, tail jump to the base destructor 0x00686830.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::RemoveFromGlobalTCs 0x00686DF0, CTCBase::GetWorld 0x00686A70, CWorld::GetFrame 0x0049D870, NUISystem::CManager::GetInstance 0x0041E5F2, CPlayerGui::IsOpen 0x004374F0
// and Open 0x004374B0; on the 3D engine slot 76 (Enable3DSceneRendering) and slot 56 (CutscenePreload); then the members.
'''+QM+''.join('#define FABLE_RETAIL_'+x+'\n' for x in 'CGAMECOMPONENT CMAINGAMECOMPONENT CMAINGAMECOMPONENT_DISPLAYENGINE SCOPED_PTR CDISPLAYENGINE_GET3DENGINE CIENGINE CINITBASECLASS CWORLD CWORLD_QUESTCOMPLETIONUI STLP_TREE_MERASE_NOINLINE CPLAYERGUI CPLAYERGUI_ISOPEN_PASS26 CPLAYERGUI_OPEN CLIST PASS22_SLIDER_PROCESS_EVENT'.split()).replace('#define FABLE_RETAIL_CGAMECOMPONENT\n','#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE\n#define FABLE_RETAIL_CGAMECOMPONENT\n')+'''#include "engine/CTCQuestCompletionUI.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/CWorld.h"
#include "engine/CPlayerGui.h"

extern template void std::_List_base<CQuestManager::CBoast, std::allocator<CQuestManager::CBoast> >::clear();   // 0x004B8C00, called out of line

CTCQuestCompletionUI::~CTCQuestCompletionUI()
{
    RemoveFromGlobalTCs();
    delete PBlack;
    PFrame = 0;
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(true);
    GetWorld().SetAsStarting3DRendering();
    for (unsigned long i = 0; i < Components.size(); ++i)
        delete Components[i];
    Components.clear();
    NUISystem::CManager::GetInstance()->ClearObservers();
    NUISystem::CManager::GetInstance()->ClearActionParams();
    NUISystem::CList::GetPreviousSelected().clear();
    NUISystem::CManager::GetInstance()->ClearBastardChild();
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().CutscenePreload(false, false);
    if (!CPlayerGui::Get().IsOpen())
        CPlayerGui::Get().Open();
}
''')
w('005e9750','''// CTCQuestCompletionUI::IsComponentSerialisable() const -- true
// Leaf: ?IsComponentSerialisable@CTCQuestCompletionUI@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9750, 3 bytes, slot 23 of the class table 0x0125589C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
'''+QM+'''#include "engine/CTCQuestCompletionUI.h"

bool CTCQuestCompletionUI::IsComponentSerialisable() const
{
    return true;
}
''')
TR='std::_Rb_tree<CWideString, std::pair<const CWideString, bool>, std::_Select1st<std::pair<const CWideString, bool> >, std::less<CWideString>, std::allocator<std::pair<const CWideString, bool> > >'
TP='#define FABLE_RETAIL_CWIDESTRING\n#define FABLE_RETAIL_STLP_MAP\n#include "fable_string.h"\n#include "stlport/fable_map.h"\n#pragma optimize("s", on)\n'
NL='// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. The instance is that of the landed 0x00485AEF, 0x00485E45 and 0x004857E0.\n'
w('004857bc','''// std::_Rb_tree_base<pair<const CWideString, bool> >::_Rb_tree_base(const allocator_type&) -- STLport 4.6 _tree.h: makes the header node of 0x18 bytes
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBVCWideString@@_N@std@@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004857BC, 22 bytes, `ret 4`, compiled for size. One call, at 0x00485ACC in the tree's constructor.
'''+NL+'// Callee: malloc 0x00BFEA0E.\n'+TP+'''
template std::_Rb_tree_base<std::pair<const CWideString, bool>, std::allocator<std::pair<const CWideString, bool> > >::_Rb_tree_base(const std::allocator<std::pair<const CWideString, bool> >&);
''')
w('00485ac5','''// std::_Rb_tree<CWideString, pair<const CWideString, bool> >::_Rb_tree(const less&, const allocator_type&) -- STLport 4.6 _tree.h: an empty tree
// Leaf: ??0?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE@ABU?$less@VCWideString@@@1@ABV?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485AC5, 42 bytes, `ret 8`, compiled for size. One call, at 0x00486064 in the map's constructor.
'''+NL+'// Callee: _Rb_tree_base 0x004857BC.\n'+TP+'''
template '''+TR+'''::_Rb_tree(const std::less<CWideString>&, const std::allocator<std::pair<const CWideString, bool> >&);
''')
w('00486055','''// std::map<CWideString, bool>::map() -- STLport 4.6 _map.h: an empty map
// Leaf: ??0?$map@VCWideString@@_NU?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00486055, 25 bytes, `ret`, compiled for size. Calls at 0x0047E060 (CTCInGameMenu::CTCInGameMenu) and 0x00595496 in 0x005953E2.
'''+NL+'// Callee: _Rb_tree 0x00485AC5.\n'+TP+'''
template std::map<CWideString, bool>::map();
''')
CS='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_INPUTPROCESS\n#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE\n#define FABLE_RETAIL_CAINPUTPROCESS_INIT\n#define FABLE_RETAIL_INPUTPROCESS_VTABLE\n'
w('006a9140','''// CInputProcessControlSpirit::CInputProcessControlSpirit(const CInputProcessGameBaseInit&) -- the input process that steers a spirit: no creature yet
// Leaf: ??0CInputProcessControlSpirit@@QAE@ABVCInputProcessGameBaseInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A9140, 43 bytes, `ret 4`. Class table: 0x0125D110 (RTTI .?AVCInputProcessControlSpirit@@). One call, at 0x004896B4 in 0x00488D10.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CInputProcessGameBase::CInputProcessGameBase 0x00687A30, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
'''+CS+'''#include "engine/CInputProcessControlSpirit.h"

CInputProcessControlSpirit::CInputProcessControlSpirit(const CInputProcessGameBaseInit& init)
    : CInputProcessGameBase(init)
{
}
''')
w('006a91d0','''// CInputProcessControlSpirit::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x0125D110
// Leaf: ??_GCInputProcessControlSpirit@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A91D0, 40 bytes, `ret 4`. The implicit destructor stands expanded in it.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Thin row of 0x006A9140: the class declares no destructor (both PDBs mark it as the compiler's), and the constructor's file holds the table.
#include "../src/compiled/00/6a/'''+path('006a9140')+'''"
''')
NN='// Name: Ego_r.pdb and FableWin.pdb.\n'
TB=' (RTTI .?AV%s@NDisplayView@@)'
w('0069e940','''// NDisplayView::CView3DThirdPerson::CView3DThirdPerson() -- the base constructor stands expanded: no camera movement yet, the 3D engine of the display engine
// Leaf: ??0CView3DThirdPerson@NDisplayView@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E940, 50 bytes. Class tables: 0x0125C7E0 (CView3DBase), then 0x0125C7F8 (CView3DThirdPerson).
'''+NN+'''// Callee: NDisplayView::CViewBase::GetDisplayEngine 0x00640030.
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#include "engine/NDisplayView_CView3DThirdPerson.h"

NDisplayView::CView3DThirdPerson::CView3DThirdPerson()
{
}
''')
w('0069e870','''// NDisplayView::CView3DBase::UpdateCameraMovementInfo(const CCamera&) -- the current camera becomes the last one; from the third update on the movement is known
// Leaf: ?UpdateCameraMovementInfo@CView3DBase@NDisplayView@@IAEXABVCCamera@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E870, `ret 4`.
'''+NN+'''#include "engine/NDisplayView_CView3DBase.h"

void NDisplayView::CView3DBase::UpdateCameraMovementInfo(const CCamera& camera)
{
    CameraMovementInfo.LastCam = CameraMovementInfo.CurrentCam;
    CameraMovementInfo.CurrentCam = camera;
    if (CameraMovementInfo.NoUpdates > 2) {
        CameraMovementInfo.MovementVector = CameraMovementInfo.LastCam.PeekWorldPos() - CameraMovementInfo.CurrentCam.PeekWorldPos();
        CameraMovementInfo.MovementVectorValid = true;
    }
    else
        ++CameraMovementInfo.NoUpdates;
}
''')
w('0069edc0','''// NDisplayView::CView3DBase::SetVWindow(const C2DBoxF&) -- keeps the window of the view
// Leaf: ?SetVWindow@CView3DBase@NDisplayView@@UAEXABVC2DBoxF@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069EDC0, 32 bytes, `ret 4`, slot 2 of the class table 0x0125C7E0.
'''+NN+'''#include "engine/NDisplayView_CView3DBase.h"

void NDisplayView::CView3DBase::SetVWindow(const C2DBoxF& window)
{
    Window = window;
}
''')
w('0069e8f0','''// NDisplayView::CView3DThirdPerson::GetCamera(const CInterpolationInfo&) -- the camera with which the world is drawn
// Leaf: ?GetCamera@CView3DThirdPerson@NDisplayView@@UAE?AVCCamera@@ABVCInterpolationInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E8F0, `ret 8`, slot 4 of the class table 0x0125C7F8.
'''+NN+'''// Callees: NDisplayView::CViewBase::PeekWorld 0x00640010, CWorld::GetCurrentRenderCamera.
#define FABLE_RETAIL_CWORLD
#include "engine/CInterpolationInfo.h"
#include "engine/CWorld.h"
#include "engine/NDisplayView_CView3DThirdPerson.h"

CCamera NDisplayView::CView3DThirdPerson::GetCamera(const CInterpolationInfo& info)
{
    return PeekWorld().GetCurrentRenderCamera(info);
}
''')
for a,l,sg,s,b in(('0069e830','?OnUninit@CViewBase@NDisplayView@@UAEXXZ','void|OnUninit()',0,'1 byte'),('0069e840','?OnInit@CViewBase@NDisplayView@@UAEXXZ','void|OnInit()',1,'1 byte'),
  ('0069e850','?SetVWindow@CViewBase@NDisplayView@@UAEXABVC2DBoxF@@@Z','void|SetVWindow(const C2DBoxF&)',2,'3 bytes, `ret 4`'),('0069e860','?Render@CViewBase@NDisplayView@@UAEXABVCInterpolationInfo@@_N@Z','void|Render(const CInterpolationInfo&, bool)',3,'3 bytes, `ret 8`')):
    f=sg.split('|')[1]
    w(a,f'''// NDisplayView::CViewBase::{f} -- the base view does nothing here
// Leaf: {l}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {b}, slot {s} of the class table 0x0125C7CC.
{NN}#include "engine/NDisplayView_CViewBase.h"

void NDisplayView::CViewBase::{f}
{{
}}
''')
MG=''.join('#define FABLE_RETAIL_CMAINGAMECOMPONENT%s\n'%x for x in('','_WORLD','_GETWORLD','_DISPLAYENGINE','_PEEKDISPLAYENGINE'))
for a,l,r,f,g,o,what in(('00640000','?GetWorld@CViewBase@NDisplayView@@IAEAAVCWorld@@XZ','CWorld&','GetWorld()','GetWorld()','24h','the world'),
 ('00640010','?PeekWorld@CViewBase@NDisplayView@@IBEABVCWorld@@XZ','const CWorld&','PeekWorld() const','GetWorld()','24h','the world, read only'),
 ('00640020','?PeekDisplayEngine@CViewBase@NDisplayView@@IBEABVCDisplayEngine@@XZ','const CDisplayEngine&','PeekDisplayEngine() const','PeekDisplayEngine()','28h','the display engine, read only'),
 ('00640030','?GetDisplayEngine@CViewBase@NDisplayView@@IAEAAVCDisplayEngine@@XZ','CDisplayEngine&','GetDisplayEngine()','GetDisplayEngine()','28h','the display engine')):
    w(a,f'''// NDisplayView::CViewBase::{f} -- {what} of the main game component
// Leaf: {l}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 9 bytes: `mov eax,[0x13b86a0] ; mov eax,[eax+{o}] ; ret`.
{NN}{MG}#include "engine/CMainGameComponent.h"
#include "engine/NDisplayView_CViewBase.h"

{r} NDisplayView::CViewBase::{f}
{{
    return CMainGameComponent::Get()->{g};
}}
''')
c=h='CTCWeapon'; v='012554FC'
WM=''.join('#define FABLE_RETAIL_'+x+'\n' for x in 'CCHARSTRING DEF_CLASS_BASE CDEFSTRINGTABLE CTCWEAPON CTCWEAPON_MEMBERS CTCWEAPON_ONCREATE CTCWEAPON_VSLOTS CTCWEAPON_VSLOTS3 CTCWEAPON_LIFETIME'.split())+'#include "fable_string.h"\n'
w('005da6a0','''// CTCWeapon::CTCWeapon(CThing&) -- the component of a thing: not loaded, never aimed, nothing killed, not wielded
// Leaf: ??0CTCWeapon@@AAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DA6A0, 52 bytes, `ret 4`. Class table: 0x012554FC (RTTI .?AVCTCWeapon@@). One call, at 0x004D3CA3 in Alloc 0x004D3C91.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb; private in the class records.
// Callee: CTCBase::CTCBase 0x00686800.
'''+WM+'''#include "engine/CTCWeapon.h"

CTCWeapon::CTCWeapon(CThing& thing)
    : CTCBase(thing)
    , ProjectileWeaponLoaded(false)
    , AimingTimeOverride(false)
    , NumThingsKilled(0)
    , TimeWielded(0)
    , Wielded(false)
{
    AimingTime = -1;
}
''')
alloc('004d3c91',c,'005da6a0',h,d=WM)
w('005dade0','''// CTCWeapon::GetInterfaceType() const -- TCI_WEAPON (72)
// Leaf: ?GetInterfaceType@CTCWeapon@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DADE0, 6 bytes, slot 21 of the class table 0x012554FC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
'''+WM+'''#include "engine/CTCWeapon.h"

ETCInterfaceType CTCWeapon::GetInterfaceType() const
{
    return TCI_WEAPON;
}
''')
w('005dadf0','''// CTCWeapon::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCWeapon@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DADF0, 25 bytes, `ret 4`, slot 22 of the class table 0x012554FC. StatGetClassTypeName stands expanded in it.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CCharString::CCharString(const char*, long) 0x0099EBF0.
'''+WM+'''#include "engine/CTCWeapon.h"

CCharString CTCWeapon::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
''')
w('005dae20','''// CTCWeapon::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x012554FC
// Leaf: ??_GCTCWeapon@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DAE20, 30 bytes, `ret 4`. It calls the implicit destructor 0x005DAE40.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Thin row of 0x005DA6A0: the class declares no destructor (both PDBs mark it as the compiler's), and the constructor's file holds the table.
#include "../src/compiled/00/5d/'''+path('005da6a0')+'''"
''')
w('005dae40','''// CTCWeapon::~CTCWeapon() -- the destructor that the compiler makes: the weapon definition is released, then the base
// Leaf: ??1CTCWeapon@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DAE40, 35 bytes, tail jump to the base destructor 0x00686830. One call, at 0x005DAE23 in 0x005DAE20.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Thin row of 0x005DA6A0: the class declares no destructor (both PDBs mark it as the compiler's), and the constructor's file holds the copy.
#include "../src/compiled/00/5d/'''+path('005da6a0')+'''"
''')
