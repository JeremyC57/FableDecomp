// CShaderRenderManager::SetFogTransform(const C4DVector&) -- stores the fog transform and marks both fog transform updates pending
// Leaf: ?SetFogTransform@CShaderRenderManager@@QAEXABVC4DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00988600, thiscall, ret 4: copies the four floats to FogTransform (+0x370) and ORs 0x6000
//   (UPDATE_FLAG_WORLD_SPACE_FOG_TRANSFORM | UPDATE_FLAG_OBJECT_SPACE_FOG_TRANSFORM) into UpdateFlags (+0x3D8).
// Identity: Ego_r.pdb + FableWin.pdb ?SetFogTransform@CShaderRenderManager@@QAEXABVC4DVector@@@Z; its retail caller
//   CEngineLightingManager::SetupDefaultFogStates (0x00B47630) binds this address as SetFogTransform (reloc_bindings). Was the stand-in
//   ?SetFogColour@CShaderRenderManager@@QAEXPAVCRGBFloatColour@@@Z on a padded local model (group-1 collision with 0x009886C0).
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_C2DBOXF
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DBoxF.h"
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::SetFogTransform(const C4DVector& transform)
{
    FogTransform = transform;
    UpdateFlags |= UPDATE_FLAG_WORLD_SPACE_FOG_TRANSFORM | UPDATE_FLAG_OBJECT_SPACE_FOG_TRANSFORM;
}
