// Leaf: ?GetPrimitiveDrawDistanceFactor@CEngine@@UBEMXZ
// NF557 (2026-11-30, NF554-1 slot-named row): ported onto engine/CEngine.h (declaration line 140, virtual const, slot 19; opt-in
//   FABLE_RETAIL_CENGINE + FABLE_RETAIL_CENGINE_OVERRIDES); Ego_r.pdb / FableWin.pdb ?GetPrimitiveDrawDistanceFactor@CEngine@@UBEMXZ. Second
//   check: Ego_r's twin 0x009AE110 reads +0x54 / +0x7C of the same two globals with the same fadd / fmul (`this` unused, `ret`).
//   Was the row-local static ?GetPrimitiveDrawDistanceFactor@CEngine@@SAMXZ. The two globals keep their row-local views.
// CEngine::GetPrimitiveDrawDistanceFactor() -- (the render settings' distance bias at +0x50 + 1) times the view record's draw-distance scale at +0x7c
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B23D00, length 24 bytes.
// Callees: none. Globals: the render settings @ 0x01436E20 and the view record @ 0x01436E80 (engine singletons). Shape: `fld [a] ; fadd 1.0 ; fmul [b]` is
// `(a + 1.0f) * b`, the result left in st(0); `this` is unused (a const virtual, `ret`).
struct SRenderSettings_01436e20 {
    unsigned char _pad[0x50];
    float m_distanceBias;                          // +0x50
};
struct SViewRecord_01436e80 {
    unsigned char _pad[0x7c];
    float m_drawDistanceScale;                     // +0x7c
};
extern SRenderSettings_01436e20* g_pRenderSettings_01436e20;   // 0x01436E20
class CEnginePrimitiveRenderer;
namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80 (the engine's primitive-renderer component; Codex name fix 2026-11-10)
// The members read here are modelled by the local SViewRecord_01436e80 view of that object (name debt: the shared
// engine/CEnginePrimitiveRenderer.h retail branch).

#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"

float CEngine::GetPrimitiveDrawDistanceFactor() const
{
    return (g_pRenderSettings_01436e20->m_distanceBias + 1.0f) * ((SViewRecord_01436e80*)NEngineInternal::GPPrimitiveRenderer)->m_drawDistanceScale;
}