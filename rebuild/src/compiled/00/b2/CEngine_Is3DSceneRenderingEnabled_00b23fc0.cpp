// Leaf: ?Is3DSceneRenderingEnabled@CEngine@@UAE_NXZ
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C00b23fc0` replaced by the shared header
//   engine/CEngine.h (declaration line 206, virtual, opt-in FABLE_RETAIL_CENGINE + FABLE_RETAIL_CENGINE_OVERRIDES); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C00b23fc0@@QAEJXZ. Fields by offset: f -> SceneFilterFlags.
//   Prerequisite includes (unknown types of the header alone): engine/CEngineInterpolationInfo.h.
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"
bool CEngine::Is3DSceneRenderingEnabled()
{ return this->SceneFilterFlags & 1; }