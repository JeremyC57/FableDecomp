// CEngine::SetSeaBodyToRender(CCharString name) -- hand the name (by value) to the water renderer's inline SetSeaBodyToRender, which copies it into RequestedSeaBodyID +0x27C
// Leaf: ?SetSeaBodyToRender@CEngine@@UAEXVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B23F00, length 57 bytes.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (the inlined SetSeaBodyToRender's by-value parameter, built in the 4-byte local), CCharString::operator=
// @ 0x0099EFB0 (on the member @ 0x01436E54 + 0x27c), ~CCharString @ 0x0099EAE0 twice: the inlined parameter's copy, then the by-value argument (callee-destroyed,
// `lea ecx,[esp+8]`). A non-static member whose `this` is unused with one by-value argument (`ret 4`).
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"
#define FABLE_RETAIL_CENGINEWATERRENDERER
#define FABLE_RETAIL_PASS22_WATER_ORIGINAL_COMPLETE_OWNER
#include "engine/CEngineWaterRenderer.h"

namespace NEngineInternal { extern CEngineWaterRenderer* GPWaterRenderer; }   // 0x01436E54

// ?SetSeaBodyToRender@CEngineWaterRenderer@@QAEXVCCharString@@@Z: Fable.exe has no copy of its own, expanded here.
inline void CEngineWaterRenderer::SetSeaBodyToRender(CCharString name)
{
    RequestedSeaBodyID = name;
}

void CEngine::SetSeaBodyToRender(CCharString name)
{
    NEngineInternal::GPWaterRenderer->SetSeaBodyToRender(name);
}
