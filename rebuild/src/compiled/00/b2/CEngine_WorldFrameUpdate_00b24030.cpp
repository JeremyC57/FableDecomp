// CEngine::WorldFrameUpdate(bool paused_render) -- once initialised and rendering, forward a world frame to every engine component whose
//   scene flags match the engine's filter; then count the frame and advance the non-interpolated world time by 1/WorldFramesPerSecond
// Leaf: ?WorldFrameUpdate@CEngine@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B24030, length 143 bytes (+ int3 padding), CIEngine-part vtable slot 9, `ret 4`.
// Callees: CEngineComponent virtual slots 10 (+0x28, PeekSceneFilterFlags) and 7 (+0x1C, WorldFrameUpdate(bool)) (engine/CEngineComponent.h,
//   FABLE_RETAIL_CENGINECOMPONENT). Float pool 0x0122DCB4 = 2^32 (the unsigned-to-float fix-up), 0x0122DED8 = 1.0f.
// NF557 (2026-11-30, NF554-1 slot-named row): ported onto engine/CEngine.h (declaration line 128, virtual, slot 9; FABLE_RETAIL_CENGINE +
//   _OVERRIDES + _TYPED_MEMBERS, the ctor 0x00B260B0's preamble: EngineComponents is the typed CArray<CEngineComponent*> at +0x168);
//   Ego_r.pdb / FableWin.pdb ?WorldFrameUpdate@CEngine@@UAEX_N@Z. Second check: Ego_r's twin 0x009B01A0 makes the same two component
//   calls (+0x28 then +0x1C, its bool argument pushed as a dword) in the same loop, at the same members 8 bytes higher. Was the row-local
//   ?WorldFrameUpdate@CEngine@@QAEXABVCEngineComponentParams@@@Z with a retail-offset CEngine view.
// Shape: the component loop re-reads `end()` every pass and keeps the argument in ebx; `mov al,[..] ; test al,al` is the bool member
//   test; `fild ; test ; jge ; fadd 2^32` is `(float)unsigned`, `fdivr [1.0f]` the `1.0f / x`, added into the double member.
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CIENGINE_INHERITED_VALIDATE
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#define FABLE_RETAIL_CENGINE_TYPED_MEMBERS
#define FABLE_RETAIL_CENGINECOMPONENT
#include "fable_string.h"
#include "engine/CInitBaseClass.h"
#include "engine/CEngine.h"
#include "engine/CEngineComponent.h"

void CEngine::WorldFrameUpdate(bool paused_render)
{
    if (IsInitialised && CurrentRenderFrame != 0) {
        for (CEngineComponent** it = EngineComponents.begin(); it != EngineComponents.end(); ++it) {
            if ((*it)->PeekSceneFilterFlags() & SceneFilterFlags)
                (*it)->WorldFrameUpdate(paused_render);
        }
    }
    ++CurrentWorldFrame;
    NonInterpolatedWorldTime += 1.0f / (float)WorldFramesPerSecond;
}
