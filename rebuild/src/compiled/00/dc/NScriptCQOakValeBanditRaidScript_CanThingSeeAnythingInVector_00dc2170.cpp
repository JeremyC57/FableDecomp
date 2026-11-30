// CQ_OakValeBanditRaidScript::CanThingSeeAnythingInVector(CScriptThing& thing, std::vector<CScriptThing>& things) -- index of the first element of `things` that `thing` can see (CanThingBe_Seen_ByOtherThing(element, thing)), or -1
// Leaf: ?CanThingSeeAnythingInVector@CQ_OakValeBanditRaidScript@NScript@@QAEJAAVCScriptThing@@AAV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z
// (Ego_r.pdb / FableWin.pdb: the engine/CQ_OakValeBanditRaidScript.h declaration (non-const first reference, STLport vector). NF551
// moved the body off the row-local class / CRetailVector models onto the header class on the landed 0x00DC08C0 preamble: Game is
// CLevelScriptBase's +0x40 member (CGameScriptInterfaceBase*), the same virtual slot.)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DC2170, length 128 bytes, `ret 8`.
// Callees: CGameScriptInterface::CanThingBe_Seen_ByOtherThing (virtual slot 632, +0x9e0; 0x0089CD10) on the script's
// Game (+0x40, re-read from the saved `this` every pass).
// Layout: STLport vector<CScriptThing> (12-byte elements; _M_start, _M_finish).
// Shape: `for (unsigned long i = 0; i < things.size(); ++i)` with size() as the signed pointer difference / 12 (imul by
// 0x2AAAAAAB) recomputed every pass, and the element as `*(begin() + i)` (the STLport operator[]; the offset is
// strength-reduced into ebp while begin() is re-read).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/TRetVoid.h"
#include "engine/CQ_OakValeBanditRaidScript.h"
#include "engine/CGameScriptInterfaceBase.h"

long NScript::CQ_OakValeBanditRaidScript::CanThingSeeAnythingInVector(CScriptThing& thing, std::vector<CScriptThing>& things)
{
    for (unsigned long i = 0; i < things.size(); ++i) {
        if (Game->CanThingBe_Seen_ByOtherThing(things[i], thing))
            return i;
    }
    return -1;
}
