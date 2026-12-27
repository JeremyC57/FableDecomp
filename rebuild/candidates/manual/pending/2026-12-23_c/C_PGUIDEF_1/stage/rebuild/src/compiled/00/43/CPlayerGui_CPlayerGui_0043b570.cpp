// CPlayerGui::CPlayerGui(const CMainGameComponent& component, CWorld& world, CGamePlayerInterface& inputInterface, CPlayerManager& playerManager, const CGraphicDataBank& graphics) -- build the player GUI: store the game objects, build the subtitle renderer and the GUI font, size the three button arrays to the PLAYER_GUI_PC definition's ability-button table, create the hero information screens manager, the seven stat bars and the 34 draw illustrators
// Leaf: ??0CPlayerGui@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCGamePlayerInterface@@AAVCPlayerManager@@ABVCGraphicDataBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043B570, 3661 bytes, thiscall, `ret 14h`, no EH frame (the PlayerGui TU is built without /EHsc,
//   like ~CPlayerGui 0x0043A570).
// Identity: Ego_r.pdb / FableWin.pdb ??0CPlayerGui@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCGamePlayerInterface@@AAVCPlayerManager@@ABVCGraphicDataBank@@@Z
//   (five reference parameters = `ret 14h`); it stores the CPlayerGui vtable 0x0123177C (rtti-vtables.tsv) and builds exactly the members
//   chunk 853's ~CPlayerGui destroys (engine/CPlayerGui.h FABLE_RETAIL_CPLAYERGUI_MEMBERS), in declaration order.
// Shape: the member-initialiser part is the implicit construction of every member (CCountedPointer zeroing, the bools / floats the
//   class's initialiser list sets, the inline CTexture / CEnginePrimitiveHandle / STLport vector and list constructors); the body sizes
//   AbilityButtons / AbilityButtonsAlpha / QuickAccessButtonsAlpha with the GUI def's ability-button count (PeekGuiDef, defined above in
//   the same TU as in retail and expanded here: the lazy GetDef<CPlayerGuiDef>("PLAYER_GUI_PC") then the def's (finish - start) / 0x5C),
//   resets the hero information screens manager (boost::scoped_ptr::reset: the old manager deleted inline), asks the component
//   IsEditorActive (slot 9; the result unused in the release build), then `new`s every stat bar and draw illustrator into its counted
//   pointer through the out-of-line CCountedPointer<T>::Reset(T*) COMDATs.
// Callees: CSubtitleRenderer(const CGraphicDataBank&) 0x0049166E, CFontManager::GetFont 0x009E2C80 (PFontManager 0x013B838C, font name
//   GUI_FONT_NAME (was g_CCharString_013b8788) "ENG_ARIAL_16"), CBaseClass() 0x0099A2D0, malloc 0x00BFEA0E (list heads), vector<long>::resize 0x004428F0,
//   vector<float>::resize 0x00442770, operator new 0x00BFEA1A, CManager(CWorld&) 0x0066EAB7, free 0x00BFEA14, operator delete 0x00BFE9BC,
//   CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetDef<CPlayerGuiDef> 0x0043FF30, CCharString 0x0099EBF0 / ~ 0x0099EAE0,
//   the stat bar / illustrator ctors and Reset COMDATs listed at each line, CDrawBase ctor 0x0064CC65, CWideString() 0x0099AED0.
// Shape (HP25, 2026-11-30, RHP19-3): the eleven drawers whose DeleteData / `??1` / `??_G` copies this TU emits are their real
//   shared-header classes on CDrawBase's retail branch (_HANDLES + _IMPLICIT_DTOR): Health, Stamina, StatUpdates, Perceivers, 2DText,
//   QuickAccessIcons, AbilityButtons, GuildSeal, MeleeActionButtonEffects, MiniMap (engine/CDrawMiniMap.h TYPED_PASS26, RHP24-2) and
//   QuestInfo; SpiritTargetingCursor too. The other drawers keep one-line models (their DeleteData copies inline only the base teardown).
//   FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS gives the inline CDrawNPCName ctor's ??_7CDrawNPCName@NPlayerGui@@6B@ retail's slot order
//   (0x01231770: slot 0 ClearPrimitivesIfNecessary 0x00644627, slot 1 ClearPrimitives 0x00442760). FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF
//   (chunk 853's ~CPlayerGui form) is not defined: in this TU it only reshaped the Melee ??1 / CDefPointer copies (RHP24-1).
// Shape (HP27, 2026-11-30, RHP25-2 debt): CDrawDamage and CDrawHighlightingTargetingCursor are their shared-header classes too (ctor
//   declarations from the HP27_DECLS opt-ins), so the CCountedPointer DeleteData copies 0x00443840 / 0x00443930 and the ??_G copies
//   0x00442D50 / 0x00442E60 destroy the +0x28 member first, as retail: Damage's list base destructor out of line (0x0043FCF0, declared
//   only: FABLE_RETAIL_NPLAYERGUI_CDRAWDAMAGE_HP27_LIST_BASE_DTOR_DECL, RHP26-3; the landed 0x0043FCF0 row is its owner), HTC's
//   CIntelligentPointer<CThing> member through ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10.
// Singleton (NF527, 2026-11-30; R525-1): FABLE_RETAIL_SINGLETON_INLINE_DTOR (HP28 opt-in of engine/CTBaseSingletonNoDefaultAlloc.h) so
//   this TU's pick-any ??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z copy is the inline empty destructor's (no ??1 call),
//   as the landed 0x0043CB60 that owns it (31 bytes, EQ there); was the out-of-line ??1 form (30 v 31 bytes).
// The default constructor of the singleton base is protected in Ego_r.pdb and FableWin.pdb: FABLE_RETAIL_SINGLETON_PROTECTED_CTOR.
#define FABLE_RETAIL_SINGLETON_INLINE_DTOR
#define FABLE_RETAIL_SINGLETON_PROTECTED_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_ABILITYBUTTONS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
// HP19 (2026-11-30, the HP17 implicit-destructor sub-shape): CDrawBase in its retail form (no destructor declared, real handle
//   elements), as the DeleteData / ??_G rows 0x00443640 / 0x00442D50 / 0x00441B90 model it, and CDrawStatUpdates from its shared header.
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
// HP25: CDrawBase's two virtuals in retail slot order (??_7CDrawNPCName slots 0 / 1 = 0x00644627 / 0x00442760)
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
// HP25: FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF dropped (RHP24-1: it reshapes only the Melee ??1 / CDefPointer copies)
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_CSUBTITLERENDERER_DTOR
#define FABLE_RETAIL_CSUBTITLERENDERER_CTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
// HP30 (2026-11-30, R523-1 / RHP27-1): the four stat bars are their shared-header classes (CStatBar / CCrimeStatBar / CMultiStatBar /
//   CAutoPickupBar) with the implicit destructors retail inlines, so the CCountedPointer DeleteData copies 0x00444D90 / 0x00444DD0 /
//   0x00444E10 / 0x00444E50 inline them as retail; the list bases 0x0043FD40 / 0x0043FD80 stay out of line (declared only, RHP26-3).
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CCRIMESTATBAR_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/NPlayerGui_CDrawNPCName.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NPlayerGui_CDrawStatUpdates.h"
namespace NParticleEngine { class CParticleEmitter; }
#include "engine/NPlayerGui_CDrawStamina.h"
// HP21: CDrawHealth from its header (the ctor declaration from the HP21_DECLS opt-in)
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_HP21_DECLS
#include "engine/NPlayerGui_CDrawHealth.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"            // HP21: the new header
#include "engine/NPlayerGui_CDraw2DText.h"                // HP22: the new header
enum EXboxControllerButton;
#include "engine/NPlayerGui_CDrawQuickAccessIcons.h"      // HP22: QAI from its header (real members)
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_IMPLICIT_DTOR
enum EEngine2DLayer;
#include "engine/NPlayerGui_CDrawAbilityButtons.h"     // HP23: AbilityButtons from its header (implicit dtor opt-in)
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawGuildSeal.h"          // HP23: GuildSeal from its header (implicit dtor opt-in)
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24
#include "engine/NPlayerGui_CDrawMeleeActionButtonEffects.h"   // HP24: MeleeActionButtonEffects from its header (HP24 opt-in: ctor + sizeof 0x48)
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP25_DECLS
#include "engine/CDrawMiniMap.h"                     // HP25: MiniMap from engine/CDrawMiniMap.h's TYPED_PASS26 class (RHP24-2) + the HP25 ctor opt-in
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSPIRITTARGETINGCURSOR_HP20_DECLS
#include "engine/NPlayerGui_CDrawSpiritTargetingCursor.h"   // HP25: STC from its header (HP20's waiting ctor opt-in)
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#include "engine/NPlayerGui_CDrawQuestInfo.h"         // HP25: QuestInfo from its header (real members, sizeof 0x5c)
// HP27: CDrawDamage / CDrawHighlightingTargetingCursor from their shared headers (ctor declarations: the HP27_DECLS opt-ins)
#define FABLE_RETAIL_NPLAYERGUI_CDRAWDAMAGE_HP27_DECLS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWDAMAGE_HP27_LIST_BASE_DTOR_DECL
#include "engine/NPlayerGui_CDrawDamage.h"
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHIGHLIGHTINGTARGETINGCURSOR_HP27_DECLS
#include "engine/NPlayerGui_CDrawHighlightingTargetingCursor.h"
// HP25: retail calls the list<long> base destructor out of line (0x0042AB73, from ~CDrawQuestInfo 0x00443D70); declared only (RHP23-2).
#include "engine/NPlayerGui_CCrimeStatBar.h"                  // HP30: the stat bars from their headers (ctors 0x0065431D / 0x00654392 /
#include "engine/NPlayerGui_CMultiStatBar.h"                  //   0x006543AF / 0x006543FF)
#include "engine/NPlayerGui_CAutoPickupBar.h"
template<> std::_List_base<long, std::allocator<long> >::~_List_base();
template<> std::_List_base<NPlayerGui::CMultiStatBar::CStatUpdate, std::allocator<NPlayerGui::CMultiStatBar::CStatUpdate> >::~_List_base();   // 0x0043FD40
template<> std::_List_base<NPlayerGui::CAutoPickupBar::CAutoPickup, std::allocator<NPlayerGui::CAutoPickupBar::CAutoPickup> >::~_List_base();   // 0x0043FD80
// HP23: the queue's deque destructor is retail's out-of-line 0x004432B0 (landed on its own fitted model, 150 bytes); declaring the explicit
// specialization (the landed `template<> ...::~_List_base();` form) keeps this TU from emitting a second copy from the shared STLport body
// (154 bytes, NEQ: its __destroy_aux call is not retail's fastcall form). The call names the same symbol either way.
template<> std::deque<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > >::~deque();

class CFontManager {
public:
    CCountedPointer<CFontBank> GetFont(const CCharString& name);         // 0x009E2C80 ?GetFont@CFontManager@@QAE?AV?$CCountedPointer@VCFontBank@@@@ABVCCharString@@@Z
};
extern CFontManager* PFontManager;                                       // 0x013B838C
namespace { extern CCharString GUI_FONT_NAME; }                               // 0x013B8788 "ENG_ARIAL_16" (the PlayerGui TU's font name static)

namespace NPlayerGui {
// List elements (Ego_r.pdb sizes; only the node size matters to the list constructors here).
class CScriptScreenText { public: unsigned char _body[0x18]; };          // Text, VPos, Colour, FontName, FrameAdded
class CScreenMessage { public: unsigned char _body[0x10]; };             // Text, FramesToShowFor, NumberOfCharactersShowing, LinesInText
// Stat bars (ctor ??0<bar>@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z; sizes from the `new` here).
// Illustrators: ??0<draw>@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@...@std@@@Z, sizes from the `new` here.
class CDrawCombatMultiplier : public CDrawBase { public: CDrawCombatMultiplier(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064E2A6
class CDrawSpiritsHealth : public CDrawBase { public: CDrawSpiritsHealth(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064D2A9
class CDrawScreenFade : public CDrawBase { public: CDrawScreenFade(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); unsigned char _body[0x2c - 0x28]; };   // 0x0064E8DC
class CDrawMoney : public CDrawBase { public: CDrawMoney(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064D2C5
class CDrawRenown : public CDrawBase { public: CDrawRenown(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064D2E1
class CDrawMorality : public CDrawBase { public: CDrawMorality(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064D2FD
class CDrawExperience : public CDrawBase { public: CDrawExperience(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064E952
class CDrawCrime : public CDrawBase { public: CDrawCrime(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064D319
class CDrawReceivedItems : public CDrawBase { public: CDrawReceivedItems(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064D335
class CDrawFishingGame : public CDrawBase { public: CDrawFishingGame(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064D351
class CDrawAutoPickups : public CDrawBase { public: CDrawAutoPickups(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064D36D
class CDrawQuickAccessIconsPC : public CDrawQuickAccessIcons { public: CDrawQuickAccessIconsPC(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); unsigned char _body[0xa0 - 0x94]; };   // 0x00657D60 (HP22: the QAI base from its header)
class CDrawScriptScreenText : public CDrawBase { public: CDrawScriptScreenText(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064DA6E
class CDrawTargetInfo : public CDrawBase { public: CDrawTargetInfo(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); unsigned char _body[0x60 - 0x28]; };   // 0x0064DAB4
class CDrawWorldTime : public CDrawBase { public: CDrawWorldTime(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x006542F7
class CDrawAbilityButtonsPC : public CDrawAbilityButtons { public: CDrawAbilityButtonsPC(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x006579B0 (HP23: the base from its header, sizeof 0x54)
class CDrawLetterBoxBlackBars : public CDrawBase { public: CDrawLetterBoxBlackBars(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064E906
class CDrawBettingHUD : public CDrawBase { public: CDrawBettingHUD(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064E92C
class CDrawProjectileTargetingCentre : public CDrawBase { public: CDrawProjectileTargetingCentre(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064E1BE
class CDrawSpiritScores : public CDrawBase { public: CDrawSpiritScores(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); };   // 0x0064D389
class CDrawMouseCursor : public CDrawBase { public: CDrawMouseCursor(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators); unsigned char _body[0x30 - 0x28]; };   // 0x00658240
}
using namespace NPlayerGui;

// Ego_r.pdb / FableWin.pdb ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ, out of line at 0x00438570 (same TU; expanded in this ctor).
const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef()
{
    if (PGuiDef.IsNull())
        CGameDefinitionManager::Get().GetDef("PLAYER_GUI_PC", &PGuiDef);
    return *reinterpret_cast<const CPlayerGuiDef*>(PGuiDef.InternalGetObject());   // header debt: CPlayerGuiDef.h flattens its CDefClassBase base
}

CPlayerGui::CPlayerGui(const CMainGameComponent& component, CWorld& world, CGamePlayerInterface& inputInterface,
                       CPlayerManager& playerManager, const CGraphicDataBank& graphics)
    : World(&world), PlayerManager(&playerManager), InputInterface(&inputInterface), Component(&component), Graphics(&graphics),
      SubtitleRenderer(graphics), PFont(PFontManager->GetFont(GUI_FONT_NAME)),
      ShowSpecialAbilityButtons(false), ShowSpecialAbilityButtonsAbilities(true), SpecialSelected(false), SpecialDeselected(false),
      AbilityButtonScale(0.0f), NormalToSpecial(false), SpecialToNormal(false),
      DrawGui(true), OldDrawGui(true), GuiMode((EPlayerGuiMode)0), FadeInTimer(0.0f), ForcedClosed(false), ShowTime(true),
      ShowMoneyBag(false), Alpha(1.0f), HeroCentreUID(0), DrawingSafeAreas(false), DrawingDebugTGA(false),
      ScreenMessagingEnabled(true), ForceAllowSubtitleToRender(false), LiveGuiMode(false), DisplayBottomHalfGUI(true)
{
    AbilityButtons.resize(PeekGuiDef().AbilityButtons.size());
    AbilityButtonsAlpha.resize(PeekGuiDef().AbilityButtons.size(), 1.0f);
    QuickAccessButtonsAlpha.resize(PeekGuiDef().AbilityButtons.size(), 1.0f);
    PHeroInfoScreensManager.reset(new NHeroInformationScreens::CManager(*World));
    Component->IsEditorActive();
    PMoney.Reset(new CStatBar(PeekGuiDef()));
    PRenown.Reset(new CStatBar(PeekGuiDef()));
    PMorality.Reset(new CStatBar(PeekGuiDef()));
    PExperience.Reset(new CStatBar(PeekGuiDef()));
    PCrime.Reset(new CCrimeStatBar(PeekGuiDef()));
    PStatUpdates.Reset(new CMultiStatBar(PeekGuiDef()));
    PAutoPickups.Reset(new CAutoPickupBar(PeekGuiDef()));
    PDrawHealth.Reset(new CDrawHealth(*this, Illustrators));
    PDrawStamina.Reset(new CDrawStamina(*this, Illustrators));
    PDrawCombatMultiplier.Reset(new CDrawCombatMultiplier(*this, Illustrators));
    PDrawSpiritsHealth.Reset(new CDrawSpiritsHealth(*this, Illustrators));
    PDrawMiniMap.Reset(new NPlayerGui::CDrawMiniMap(*this, Illustrators));   // qualified: engine/CDrawMiniMap.h also defines the flat global struct
    PDrawScreenFade.Reset(new CDrawScreenFade(*this, Illustrators));
    PDrawMoney.Reset(new CDrawMoney(*this, Illustrators));
    PDrawRenown.Reset(new CDrawRenown(*this, Illustrators));
    PDrawMorality.Reset(new CDrawMorality(*this, Illustrators));
    PDrawExperience.Reset(new CDrawExperience(*this, Illustrators));
    PDrawCrime.Reset(new CDrawCrime(*this, Illustrators));
    PDrawReceivedItems.Reset(new CDrawReceivedItems(*this, Illustrators));
    PDrawFishingGame.Reset(new CDrawFishingGame(*this, Illustrators));
    PDrawStatUpdates.Reset(new CDrawStatUpdates(*this, Illustrators));
    PDrawAutoPickups.Reset(new CDrawAutoPickups(*this, Illustrators));
    PDrawPerceivers.Reset(new CDrawPerceivers(*this, Illustrators));
    PDrawDamage.Reset(new CDrawDamage(*this, Illustrators));
    PDrawQuestInfo.Reset(new CDrawQuestInfo(*this, Illustrators));
    PDrawGuildSeal.Reset(new CDrawGuildSeal(*this, Illustrators));
    PDrawScriptScreenText.Reset(new CDrawScriptScreenText(*this, Illustrators));
    PDrawTargetInfo.Reset(new CDrawTargetInfo(*this, Illustrators));
    PDrawHighlightingTargetingCursor.Reset(new CDrawHighlightingTargetingCursor(*this, Illustrators));
    PDrawWorldTime.Reset(new CDrawWorldTime(*this, Illustrators));
    PDrawLetterBoxBlackBars.Reset(new CDrawLetterBoxBlackBars(*this, Illustrators));
    PDrawBettingHUD.Reset(new CDrawBettingHUD(*this, Illustrators));
    PDrawProjectileTargetingCentre.Reset(new CDrawProjectileTargetingCentre(*this, Illustrators));
    PDrawMeleeActionButtonEffects.Reset(new CDrawMeleeActionButtonEffects(*this, Illustrators));
    PDrawSpiritScores.Reset(new CDrawSpiritScores(*this, Illustrators));
    PDrawSpiritTargetingCursor.Reset(new CDrawSpiritTargetingCursor(*this, Illustrators));
    PDraw2DText.Reset(new CDraw2DText(*this, Illustrators));
    PDrawMouseCursor.Reset(new CDrawMouseCursor(*this, Illustrators));
    PDrawNPCName.Reset(new CDrawNPCName(*this, Illustrators));
    PDrawAbilityButtons.Reset(new CDrawAbilityButtonsPC(*this, Illustrators));
    PDrawQuickAccessIcons.Reset(new CDrawQuickAccessIconsPC(*this, Illustrators));
}