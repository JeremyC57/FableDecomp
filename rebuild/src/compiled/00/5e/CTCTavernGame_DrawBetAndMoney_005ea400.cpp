// CTCTavernGame::DrawBetAndMoney(const CEnginePrimitivePrepareInfo&, float, float, float, float, float, float) -- draw the bet box, the money box (money flag set while the game state is 5) and, when both its coordinates are non-zero, a third box whose width comes from the tavern-game def
// Leaf: ?DrawBetAndMoney@CTCTavernGame@@UAEXABVCEnginePrimitivePrepareInfo@@MMMMMM@Z
// Naming wave 18: PDisplayManager is GPDisplayManager (?GPDisplayManager@@3PAVCDisplayManager@@A); ChatGPT pass 10 audit, raw Ego_r public.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EA400, length 592 bytes, `ret 0x1c`.
// Callees: CDefClassBase::GetSubDef<CTavernGameDef> @ 0x005ED4A0, CDisplayManager::GetRenderTargetDimensions @ 0x009BEDC0 on
// g_pDisplayDevice 0x013B8390, PeekGuiDef @ 0x00438570, DrawStatBoxWithText @ 0x00646A46 (__fastcall), ~CWideString @ 0x0099B510,
// the game's text virtuals at vtable +0xbc / +0xc0 / +0xc4 (CWideString by hidden pointer).
// Layout: retail CTCTavernGame with 12-byte STLport vectors (see differ/005ea650.cpp): three handle vectors +0x5c / +0x68 / +0x74
// (the DrawStatBoxWithText edx argument), the game state +0xa8 (compared with 5); the tavern-game def's third-box width +0x10c.
// Shape: the landed CTCBetting::DrawPreparePrimitivesForRendering (0x007E5680) form -- a zeroed CDefPointer released by its
// inline null-tested destructor, each box one call with a C2DVector temporary of `coordinate x screen size`; the money box
// is an if/else of two full calls (tail-merged) and a same-TU stand-in GetSubDef body keeps the def pointer in ebx.
// NFB8 (run statbar): the stat boxes are drawn by the shared NPlayerGui::CStatBar::DrawStatBoxWithText (engine/NPlayerGui_CStatBar.h opt-in
//   FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW, Ego_r.pdb / FableWin.pdb ?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIX...) on the shared
//   std::vector<CEnginePrimitiveHandle>, CPlayerGui::PeekGuiDef, CPlayerGuiDef (the width argument is the def's StatBoxGoldGraphic +0x2E8, both
//   PDBs), C2DVector, C2DExtentsI and CDisplayManager; was a free DrawStatBoxWithText on a local handle vector.
#include "fable_compiler.h"
#include <stddef.h>
// NF170 (q4278, 2026-11-20): the sub-def call 0x005ED4A0 is the shared CDefClassBase::GetSubDef<CTavernGameDef> template (Ego_r.pdb +
//   FableWin.pdb ??$GetSubDef@VCTavernGameDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z; the callee pushes the literal
//   'CTavernGameDef'), its noinline body visible (engine/CDefClassBase_GetSubDef.h FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE), on the
//   shared CDefPointer / CTavernGameDef (Ego_r member names) and fable_string.h. Was a local def / CDefPointer / CDefClassBase model (and
//   local string classes) with a stand-in GetSubDef body.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW
#include "fable_string.h"
#include "engine/CTavernGameDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/C2DVector.h"
#include "engine/C2DExtentsI.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/NPlayerGui_CStatBar.h"
extern CDisplayManager* GPDisplayManager;      // 0x013B8390
class CEnginePrimitivePrepareInfo;

struct CThingWithDef {
    unsigned char  _pad00[0x70];
    CDefClassBase* PBaseDef;                    // +0x70
};

class CTCTavernGame {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual CWideString GetBetText();           // +0xbc
    virtual CWideString GetMoneyText();         // +0xc0
    virtual CWideString GetThirdText();         // +0xc4
    CThingWithDef* ParentThing;                 // +0x04
    unsigned char  _pad08[0x5c - 0x08];
    std::vector<CEnginePrimitiveHandle> BetHandles;   // +0x5c
    std::vector<CEnginePrimitiveHandle> MoneyHandles; // +0x68
    std::vector<CEnginePrimitiveHandle> ThirdHandles; // +0x74
    unsigned char  _pad80[0xa8 - 0x80];
    long           State;                       // +0xa8
    virtual void DrawBetAndMoney(const CEnginePrimitivePrepareInfo& info, float betX, float betY, float moneyX, float moneyY,
                         float thirdX, float thirdY);
};

void CTCTavernGame::DrawBetAndMoney(const CEnginePrimitivePrepareInfo& info, float betX, float betY, float moneyX,
                                    float moneyY, float thirdX, float thirdY)
{
    CDefPointer<const CTavernGameDef> def;
    ParentThing->PBaseDef->GetSubDef(&def);
    NPlayerGui::CStatBar::DrawStatBoxWithText(info, BetHandles,
                        C2DVector(betX * GPDisplayManager->GetRenderTargetDimensions().X,
                                  betY * GPDisplayManager->GetRenderTargetDimensions().Y),
                        CPlayerGui::PeekGuiDef().StatBoxGoldGraphic, GetBetText(), 0, 0xff, false);
    if (State == 5)
        NPlayerGui::CStatBar::DrawStatBoxWithText(info, MoneyHandles,
                            C2DVector(moneyX * GPDisplayManager->GetRenderTargetDimensions().X,
                                      moneyY * GPDisplayManager->GetRenderTargetDimensions().Y),
                            CPlayerGui::PeekGuiDef().StatBoxGoldGraphic, GetMoneyText(), 0, 0xff, true);
    else
        NPlayerGui::CStatBar::DrawStatBoxWithText(info, MoneyHandles,
                            C2DVector(moneyX * GPDisplayManager->GetRenderTargetDimensions().X,
                                      moneyY * GPDisplayManager->GetRenderTargetDimensions().Y),
                            CPlayerGui::PeekGuiDef().StatBoxGoldGraphic, GetMoneyText(), 0, 0xff, false);
    if (thirdX != 0.0f && thirdY != 0.0f)
        NPlayerGui::CStatBar::DrawStatBoxWithText(info, ThirdHandles,
                            C2DVector(thirdX * GPDisplayManager->GetRenderTargetDimensions().X,
                                      thirdY * GPDisplayManager->GetRenderTargetDimensions().Y),
                            def->MoneyBagGraphic, GetThirdText(), 0, 0xff, false);
}