// CTCBetting::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- while betting input is on, draw the bet box and the player's money box at their def positions (screen fractions of the render target)
// Leaf: ?DrawPreparePrimitivesForRendering@CTCBetting@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retry 10b (getsw sweep, FIXES B-15): the base def is read through an inline getter `GetBaseDef()`; the plain member read gives the parked register/scheduling difference.
// Naming wave 18: PDisplayManager is GPDisplayManager (?GPDisplayManager@@3PAVCDisplayManager@@A); ChatGPT pass 10 audit, raw Ego_r public.
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E5680, 320 bytes, `ret 4`.
// Callees: CDefClassBase::GetSubDef<CBettingDef> 0x007E5820, CDisplayManager::GetRenderTargetDimensions() 0x009BEDC0 on
//   g_pDisplayDevice 0x013B8390 (C2DExtentsI by hidden pointer, twice per position), CTCBetting::GetBetText 0x007E50C0
//   (descriptive; manifest "CTCSinglePersonOccupiable::IsOfType" is propagated), CTCBetting::GetPlayersMoney 0x007E5570,
//   PeekGuiDef 0x00438570 (__fastcall), DrawStatBoxWithText(const CEnginePrimitivePrepareInfo&, vector<
//   CEnginePrimitiveHandle>&, const C2DVector&, long, const CWideString&, long, unsigned char, bool) 0x00646A46
//   (__fastcall), ~CWideString 0x0099B510; the def's virtual Destroy (slot 1) on release.
// Globals: CTCAIScratchpad::BettingActive 0x013BAE1D.
// Layout = Ego_r.pdb CTCBetting with 12-byte retail vectors: BetHandles +0x10, MoneyHandles +0x1C; the betting def's bet
//   box position +0x28, money box position +0x30 (descriptive); the GUI def's stat-box width +0x2E8 (descriptive).
// Shape: the def pointer is a zeroed local released by its inline destructor (the null test folds on the path that read
//   it); each box is one DrawStatBoxWithText call with a C2DVector temporary built from `def x screen size` (Y first:
//   arguments evaluate right to left) and the text a by-value CWideString temporary. The def object is read once into a
//   named local; a same-TU stand-in GetSubDef body lets VC7.1 keep it in esi and reuse the pointer's frame word (the
//   retail 0x20 frame).
// Tried: the def through operator-> at each use (0x24 frame, def copied to two registers), the named def local alone
//   (0x24 frame), an out pointer plus a releasing holder (0x24 frame); the base def through the inline GetBaseDef()
//   accessor fixes the last register rotation.
// NFB8 (run statbar): the stat box is drawn by the shared NPlayerGui::CStatBar::DrawStatBoxWithText (engine/NPlayerGui_CStatBar.h opt-in
//   FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW, Ego_r.pdb / FableWin.pdb ?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIX...) on the shared
//   std::vector<CEnginePrimitiveHandle>, CPlayerGui::PeekGuiDef and CPlayerGuiDef (the width argument is the def's StatBoxGoldGraphic +0x2E8,
//   both PDBs); was a free DrawStatBoxWithText on a local handle vector.
// B_SH_UNIT_00657BA0 (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x007E5820 GetSubDef<CBettingDef> is called by its own name.
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CBETTINGDEF
#define FABLE_RETAIL_CTCBETTING
#define FABLE_RETAIL_CTCBETTING_GETBET
#define FABLE_RETAIL_CTCBETTING_DRAWPREPARE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW
#define FABLE_RETAIL_CTCAISCRATCHPAD_BETTING
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBettingDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/NPlayerGui_CStatBar.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CTCBetting.h"

extern CDisplayManager* GPDisplayManager;

void CTCBetting::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    CDefPointer<const CBettingDef> def;
    if (CTCAIScratchpad::BettingActive) {
        if (GetParentThing().PeekBaseDef().GetSubDef(&def)) {
            NPlayerGui::CStatBar::DrawStatBoxWithText(info, BetHandles,
                                C2DVector(def->BetX * GPDisplayManager->GetRenderTargetDimensions().X,
                                          def->BetY * GPDisplayManager->GetRenderTargetDimensions().Y),
                                CPlayerGui::PeekGuiDef().StatBoxGoldGraphic, GetBet(), 0, 0xff, false);
            NPlayerGui::CStatBar::DrawStatBoxWithText(info, MoneyHandles,
                                C2DVector(def->MoneyX * GPDisplayManager->GetRenderTargetDimensions().X,
                                          def->MoneyY * GPDisplayManager->GetRenderTargetDimensions().Y),
                                CPlayerGui::PeekGuiDef().StatBoxGoldGraphic, GetPlayersMoney(), 0, 0xff, true);
        }
    }
}
