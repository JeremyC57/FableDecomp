// CTCTavernGameSpotTheAddition::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- DrawPreparePrimitivesForRendering override: base draw-prepare, then while the game is played fetches (and immediately drops) the spot-the-addition definition
// Leaf: ?DrawPreparePrimitivesForRendering@CTCTavernGameSpotTheAddition@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe @ 0x007D7EC0, 66 bytes (vtable 0x0126F814 slot 11, `ret 4`).
// Callees: CTCTavernGame::DrawPreparePrimitivesForRendering 0x005ECA50 (non-virtual base call),
//          CDefClassBase::GetSubDef<T>(CDefPointer<T>*) 0x007D9A80 (bool; result unused).
// The definition comes from the parent thing (+4) -> +0x70; whatever used it was compiled out, so
// only the CDefPointer's construction and destruction remain.
// Shape: the def pointer is a one-word class (null constructor, destructor `if (p && --p->ref == 0)
//        p->Destroy()`, virtual slot 1); VC7.1 homes it in the dead `context` argument slot
//        (`lea ecx,[esp+8]`, `mov [esp+0Ch],0` after the push). IsBeingPlayed is +0x20 (PDB +0x28).
// NF49 (round 7): the string and def classes come from the shared headers (were local CRenderContext / CDefObject / CDefPointer / CDefClassBase models
// and a same-TU stand-in GetSubDef body): the call at 0x007D9A80 is the member template
// ??$GetSubDef@VCTavernGameSpotTheAdditionDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameSpotTheAdditionDef@@@@@Z (Ego_r.pdb / FableWin.pdb), its body visible
// and kept out of line (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, the 0x0066BC10 idiom); GFIntToCharString / the CWideString
// operator+ overloads / CCharString::ToWideString are the fable_string.h / engine/fable_script_text.h declarations.
// Port (WN2B, wfn2 2026-12-01; co-binder of 0x007D4A60 for T3 nf310 0x005ECA50): onto engine/CTCTavernGameSpotTheAddition.h
//   (FABLE_RETAIL_CTCTAVERNGAME chain, FABLE_RETAIL_C3DVECTOR_PACKED): the self is the header's slot 11 override
//   ?DrawPreparePrimitivesForRendering@CTCTavernGameSpotTheAddition@@UAEXABVCEnginePrimitivePrepareInfo@@@Z (was the made-up
//   ?vfunc_11@CTCTavernGameSpotTheAddition@@QAEXPAUCRenderContext@@@Z on a local CTCTavernGame model) and the base call binds the PDB
//   virtual ?DrawPreparePrimitivesForRendering@CTCTavernGame@@UAEXABVCEnginePrimitivePrepareInfo@@@Z (was the stand-in
//   ?DrawPreparePrimitivesForRendering@CTCTavernGame@@QAEXPAUCRenderContext@@@Z). The parent's base def is the header's inline
//   CThing::PeekBaseDef() (the PBaseDef word +0x70); the GetSubDef<CTavernGameSpotTheAdditionDef> body stays visible no-inline (NF49).
#include <stddef.h>   // wchar_t = unsigned short under VC7.1 without /Zc:wchar_t
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/fable_script_text.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTavernGameSpotTheAdditionDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGameSpotTheAddition.h"

void CTCTavernGameSpotTheAddition::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    CTCTavernGame::DrawPreparePrimitivesForRendering(info);
    if (IsBeingPlayed) {
        CDefPointer<const CTavernGameSpotTheAdditionDef> def;
        ParentThing->PeekBaseDef().GetSubDef(&def);
    }
}
