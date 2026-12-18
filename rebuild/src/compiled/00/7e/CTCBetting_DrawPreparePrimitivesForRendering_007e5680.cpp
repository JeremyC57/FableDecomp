// CTCBetting::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- while betting input is on, draw the bet box and the player's money box at their def positions (screen fractions of the render target)
// Retry 10b (getsw sweep, FIXES B-15): the base def is read through an inline getter `GetBaseDef()`; the plain member read gives the parked register/scheduling difference.
// Leaf: ?DrawPreparePrimitivesForRendering@CTCBetting@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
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
#include "fable_compiler.h"
#include <stddef.h>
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
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/NPlayerGui_CStatBar.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
extern CDisplayManager* GPDisplayManager;      // 0x013B8390

// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE1D binds ?BettingActive@CTCAIScratchpad@@2_NA (was the descriptive g_bBettingInputEnabled): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCAISCRATCHPAD_BETTING.
#define CDefPointer CDefPointerHdr   // the row keeps its own models below
#define CDefClassBase CDefClassBaseHdr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_BETTING
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#undef CDefPointer
#undef CDefClassBase
class CEnginePrimitivePrepareInfo;


class CBettingDef { public:
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long          RefCount;                     // +0x04
    unsigned char _pad08[0x28 - 0x08];
    float         BetBoxX;                      // +0x28
    float         BetBoxY;                      // +0x2c
    float         MoneyBoxX;                    // +0x30
    float         MoneyBoxY;                    // +0x34
    FABLE_FORCEINLINE void Release()
    {
        if (--RefCount == 0)
            Destroy();
    }
};
template <class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) {}
    FABLE_FORCEINLINE ~CDefPointer()
    {
        if (Object)
            Object->Release();
    }
    T* operator->() const { return Object; }
};
class CDefClassBase { public:
    bool GetSubDef(CDefPointer<CBettingDef>* out);   // 0x007E5820
};
CBettingDef* FindRef_GetSubDef_0();             // stand-in callee of the stand-in body below
// Same-TU stand-in for GetSubDef (the real one is out of line in retail; LTCG knew it): it only writes the out pointer,
// so VC7.1 knows the def pointer's address does not escape the call (the 0x007E4B60 / 0x00702B10 precedent).
#pragma auto_inline(off)
bool CDefClassBase::GetSubDef(CDefPointer<CBettingDef>* out)
{
    CBettingDef* def = FindRef_GetSubDef_0();
    if (!def)
        return false;
    out->Object = def;
    return true;
}
#pragma auto_inline(on)
struct CThingWithDef {
    unsigned char  _pad00[0x70];
    CDefClassBase* PBaseDef;                    // +0x70
    CDefClassBase* GetBaseDef() const { return PBaseDef; }
};

class CTCBetting {
public:
    CThingWithDef* ParentThing;                 // +0x04
    unsigned char  _pad08[0x10 - 0x08];
    std::vector<CEnginePrimitiveHandle> BetHandles;    // +0x10
    std::vector<CEnginePrimitiveHandle> MoneyHandles;  // +0x1c
    CWideString GetBetText();                   // 0x007E50C0
    CWideString GetPlayersMoney();              // 0x007E5570
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);
};

void CTCBetting::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    CDefPointer<CBettingDef> def;
    if (CTCAIScratchpad::BettingActive) {
        if (ParentThing->GetBaseDef()->GetSubDef(&def)) {
            CBettingDef* bettingDef = def.Object;
            NPlayerGui::CStatBar::DrawStatBoxWithText(info, BetHandles,
                                C2DVector(bettingDef->BetBoxX * GPDisplayManager->GetRenderTargetDimensions().X,
                                          bettingDef->BetBoxY * GPDisplayManager->GetRenderTargetDimensions().Y),
                                CPlayerGui::PeekGuiDef().StatBoxGoldGraphic, GetBetText(), 0, 0xff, false);
            NPlayerGui::CStatBar::DrawStatBoxWithText(info, MoneyHandles,
                                C2DVector(bettingDef->MoneyBoxX * GPDisplayManager->GetRenderTargetDimensions().X,
                                          bettingDef->MoneyBoxY * GPDisplayManager->GetRenderTargetDimensions().Y),
                                CPlayerGui::PeekGuiDef().StatBoxGoldGraphic, GetPlayersMoney(), 0, 0xff, true);
        }
    }
}