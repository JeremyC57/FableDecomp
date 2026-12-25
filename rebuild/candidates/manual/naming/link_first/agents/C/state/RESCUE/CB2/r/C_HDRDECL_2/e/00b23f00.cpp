// CEngine::SetSeaBodyToRender(CCharString name) -- hand the name to the water renderer, whose expanded setter copies it into RequestedSeaBodyID (+0x27c)
// Leaf: ?SetSeaBodyToRender@CEngine@@UAEXVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B23F00, length 57 bytes; slot 63 of CEngine's class table 0x012A0F3C.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (the inlined setter's by-value parameter, built in the 4-byte local),
// CCharString::operator= @ 0x0099EFB0 (on the member of NEngineInternal::GPWaterRenderer 0x01436E54), ~CCharString @ 0x0099EAE0 twice: the
// inlined parameter's copy, then the by-value argument (callee-destroyed, `lea ecx,[esp+8]`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#define FABLE_RETAIL_CENGINEWATERRENDERER
#define FABLE_RETAIL_CENGINEWATERRENDERER_SETSEABODYTORENDER_INLINE
#include "fable_string.h"
#include "engine/CEngineWaterRenderer.h"
#include "engine/CEngine.h"
namespace NEngineInternal { extern CEngineWaterRenderer* GPWaterRenderer; }   // 0x01436E54

void CEngine::SetSeaBodyToRender(CCharString name)
{
    NEngineInternal::GPWaterRenderer->SetSeaBodyToRender(name);
}
