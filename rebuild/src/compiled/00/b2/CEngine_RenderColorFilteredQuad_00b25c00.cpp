// CEngine::RenderColorFilteredQuad(float x, float y, const C4DVector& colour, float width, float height, CTexture* texture) -- draw one colour-filtered screen quad inside a render-state capture block, with the default render states and vertex-shader constant layout 3, restoring the previous layout afterwards
// Leaf: ?RenderColorFilteredQuad@CEngine@@UAEXMMABVC4DVector@@MMPAVCTexture@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B25C00, length 124 bytes (+ int3 padding).
// Callees: CEngine::SetDefaultRenderStates() @ 0x00B24850 (on `this`, which is still in ecx), CShaderRenderManager::SetVertexShaderConstantLayout(long)
// @ 0x0098B5E0 (on the global object @ 0x013BC470, current layout at +8), CEngineScreenEffectColourFilter::RenderColorFilteredQuad(...) @ 0x00B5AF80
// (on the object behind the global @ 0x01436E40, the six arguments forwarded), CRenderStateManager::RestoreCaptureBlock() @ 0x00A05840 (on the
// global @ 0x013CB508). Argument names are descriptive (manifest prototype: float, float, const C4DVector&, float, float, CTexture*).
// Layout: PDB CRenderStateManager: StateStack (CStateStackElement[1024], 8 bytes each) +0x08, StateStackSize +0x2808, CurrentBookmarkMask
// +0x2814, BookmarkDummyState +0x3a24.
// Shape: the inlined capture-block push (`lea edx,[eax+2808h]` then `inc dword ptr [edx]`: the stack size through a reference, the dummy
// state stored into the next stack slot, the bookmark mask shifted left); the current layout read into esi before the `SetVertex...(3)`
// call; the six arguments pushed right to left; the render-state manager pointer re-read for the restore.
class CTexture;

// NF52 (round 7): C4DVector and CShaderRenderManager come from their shared headers; the singleton is
// CShaderRenderManager::SingletonInstance (?SingletonInstance@CShaderRenderManager@@0V1@A, 0x013BC470, through Get()) and the
// layout read is the header's PeekVertexShaderConstantLayout() (CurrentVSConstantLayoutIndex +0x08). Were local models and the
// made-up extern g_ShaderRenderManager (C4DVector through engine/CShaderRenderManager.h, which sets FABLE_RETAIL_C4DVECTOR).
#include "engine/CShaderRenderManager.h"

#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE
#include "engine/CRenderStateCaptureBlock.h"
#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER
#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER_MEMBERS
#include "engine/CEngineScreenEffectColourFilter.h"
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"

namespace NEngineInternal { extern CEngineScreenEffectColourFilter* GPScreenEffectColourFilter; }   // 0x01436E40

void CEngine::RenderColorFilteredQuad(float x, float y, const C4DVector& colour, float width, float height, CTexture* texture)
{
    CRenderStateScopedCaptureBlock capture;
    SetDefaultRenderStates();
    long layout = CShaderRenderManager::Get().PeekVertexShaderConstantLayout();
    CShaderRenderManager::Get().SetVertexShaderConstantLayout(3);
    NEngineInternal::GPScreenEffectColourFilter->RenderColorFilteredQuad(x, y, colour, width, height, texture);
    CShaderRenderManager::Get().SetVertexShaderConstantLayout(layout);
}
