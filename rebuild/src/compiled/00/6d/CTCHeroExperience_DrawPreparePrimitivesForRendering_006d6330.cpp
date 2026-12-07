// CTCHeroExperience::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) -- empty override (the component draws nothing)
// Leaf: ?DrawPreparePrimitivesForRendering@CTCHeroExperience@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D6330, 3 bytes (`ret 4`). CTCHeroExperience vtable 0x0125F6C4 slot 11.
// Names: Ego_r.pdb / FableWin.pdb ?DrawPreparePrimitivesForRendering@CTCHeroExperience@@UAEXABVCEnginePrimitivePrepareInfo@@@Z (public virtual),
//   the spelling the CTCHeroExperience vftable carries (vtgate2 of the ported ctor TU, run he). Port (agent DEF33): was a row-local
//   `class CTCHeroExperience` with a made-up `void DrawPreparePrimitivesForRendering(int)` (QAEXH); now engine/CTCHeroExperience.h, whose
//   retail branch declares the override.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

void CTCHeroExperience::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&)
{
}
