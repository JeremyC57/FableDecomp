// CTCCombat::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) -- the component draws nothing: ignores the prepare info
// Leaf: ?DrawPreparePrimitivesForRendering@CTCCombat@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00733200, 3 bytes, thiscall: `ret 4`.
// Identity: slot 11 of CTCCombat's vtable 0x0126724C (rebuild/manifest/rtti-vtables.tsv; the only reference), the CTCBase slot 11
//   DrawPreparePrimitivesForRendering override (engine/CTCBase.h); Ego_r.pdb + FableWin.pdb name sets
//   ?DrawPreparePrimitivesForRendering@CTCCombat@@UAEXABVCEnginePrimitivePrepareInfo@@@Z.
// Model: engine/CTCCombat.h (retail branch) with the add-only declaration opt-in FABLE_RETAIL_CTCCOMBAT_DRAWPREPARE (this kit).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_DRAWPREPARE
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"

void CTCCombat::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&)
{
}
