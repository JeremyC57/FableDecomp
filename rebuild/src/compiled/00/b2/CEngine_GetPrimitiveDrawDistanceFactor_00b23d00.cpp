// Leaf: ?GetPrimitiveDrawDistanceFactor@CEngine@@UBEMXZ
// NF557 (2026-11-30, NF554-1 slot-named row): ported onto engine/CEngine.h (declaration line 140, virtual const, slot 19; opt-in
//   FABLE_RETAIL_CENGINE + FABLE_RETAIL_CENGINE_OVERRIDES); Ego_r.pdb / FableWin.pdb ?GetPrimitiveDrawDistanceFactor@CEngine@@UBEMXZ. Second
//   check: Ego_r's twin 0x009AE110 reads +0x54 / +0x7C of the same two globals with the same fadd / fmul (`this` unused, `ret`).
//  Was the row-local static ?GetPrimitiveDrawDistanceFactor@CEngine@@SAMXZ.
// CEngine::GetPrimitiveDrawDistanceFactor() -- (the engine definition's GamePrimitiveDefaultFadeRangeRatio +0x50, plus 1) times the primitive renderer's DrawDistanceFactor +0x7C
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B23D00, length 24 bytes.
// Callees: none. Globals: GPEngineDef 0x01436E20 and GPPrimitiveRenderer 0x01436E80. Shape: `fld [a] ; fadd 1.0 ; fmul [b]` is
// `(a + 1.0f) * b`, the result left in st(0); `this` is unused (a const virtual, `ret`).
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"
#define FABLE_RETAIL_CENGINEDEF_CLASS
#include "engine/CEngineDef.h"
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#include "engine/CEnginePrimitiveRenderer.h"

namespace NEngineInternal { extern const CEngineDef* GPEngineDef; }   // 0x01436E20
namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80

float CEngine::GetPrimitiveDrawDistanceFactor() const
{
    return (NEngineInternal::GPEngineDef->GamePrimitiveDefaultFadeRangeRatio + 1.0f) * NEngineInternal::GPPrimitiveRenderer->DrawDistanceFactor;
}
