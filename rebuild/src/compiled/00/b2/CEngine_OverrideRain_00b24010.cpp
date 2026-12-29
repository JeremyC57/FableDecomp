// CEngine::OverrideRain(float amount) -- override the weather renderer's rain amount (a CIEngine interface forwarder)
// Leaf: ?OverrideRain@CEngine@@UAEXM@Z
// Flags: none
// Grade: RELOCATION_MATCH (q.py, cl 13.10.3077, no flags)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B24010, length 11 bytes: `mov ecx,[0x01436E44] ; jmp 0x00B50EE0`.
// Identity: slot 80 of the CEngine vtable 0x012A0F3C (RTTI CEngine : CIEngine) points here; Ego_r.pdb and FableWin.pdb both carry
//   ?OverrideRain@CEngine@@UAEXM@Z (the virtual CIEngine method, `this` never read).
// Callee: CEngineWeatherRenderer::OverrideRain @ 0x00B50EE0, Ego_r + FableWin ?OverrideRain@CEngineWeatherRenderer@@QAEXM@Z;
//   its `ret 4h` pops the same 1 stack argument, so VC7.1 passes them through untouched and tail-jumps.
// Global: ?GPWeatherRenderer@NEngineInternal@@3PAVCEngineWeatherRenderer@@A 0x01436E44 (Ego_d.pdb).
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_OVERRIDEWEATHER
#include "engine/CEngineWeatherRenderer.h"

namespace NEngineInternal { extern CEngineWeatherRenderer* GPWeatherRenderer; }   // 0x01436E44

void CEngine::OverrideRain(float amount)
{
    NEngineInternal::GPWeatherRenderer->OverrideRain(amount);
}
