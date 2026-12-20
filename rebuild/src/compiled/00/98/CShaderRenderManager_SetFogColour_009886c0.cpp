// CShaderRenderManager::SetFogColour(const CRGBFloatColour&) -- stores the fog colour and marks the fog colour update pending
// Leaf: ?SetFogColour@CShaderRenderManager@@QAEXABVCRGBFloatColour@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009886C0, thiscall, ret 4: copies the four floats to FogColour (+0x1BC) and ORs 0x20000
//   (UPDATE_FLAG_FOG_COLOUR) into UpdateFlags (+0x3D8).
// Identity: Ego_r.pdb + FableWin.pdb ?SetFogColour@CShaderRenderManager@@QAEXABVCRGBFloatColour@@@Z; its retail caller
//   CEngineLightingManager::SetupDefaultFogStates (0x00B47630) binds this address as SetFogColour (reloc_bindings). Was
//   ?SetFogColour@CShaderRenderManager@@QAEXPAVCRGBFloatColour@@@Z (pointer parameter) on a padded local model, the spelling 0x00988600
//   also defined (group-1 collision).
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_C2DBOXF
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DBoxF.h"
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::SetFogColour(const CRGBFloatColour& colour)
{
    FogColour = colour;
    UpdateFlags |= UPDATE_FLAG_FOG_COLOUR;
}
