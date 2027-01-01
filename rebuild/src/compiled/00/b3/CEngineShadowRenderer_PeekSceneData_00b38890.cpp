// CEngineShadowRenderer::PeekSceneData() -- Return a copy of the owned value.
// Leaf: ?PeekSceneData@CEngineShadowRenderer@@QAE?BVCShadowRendererSceneData@@XZ
// Identity: Own scene field+12, copy helper00b38600; FableWin exact const-by-value PeekSceneData, caller00b330ee.
// Callee: the copy constructor of CShadowRendererSceneData 0x00B38600.
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_PEEKSCENEDATA
#define FABLE_RETAIL_CSHADOWRENDERERSCENEDATA_COPY
#include "engine/CEngineShadowRenderer.h"

// Fidelity: scaffolding, not retail. PeekSceneData is an inline function of engine_shadow_renderer2.hpp (line 86, FableWin.pdb); this helper is never called and only
// makes the compiler write the function's own copy into this object.
namespace {
template<int N> void EmitPeekSceneData(CEngineShadowRenderer* renderer) { renderer->PeekSceneData(); }
template void EmitPeekSceneData<0>(CEngineShadowRenderer*);
}
