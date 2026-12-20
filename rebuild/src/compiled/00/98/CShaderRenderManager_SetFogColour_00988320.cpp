// CShaderRenderManager::SetCameraPos(const C3DVector&) -- stores the camera position and marks the camera position update pending
// Leaf: ?SetCameraPos@CShaderRenderManager@@QAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00988320, thiscall, ret 4: copies the three floats to CameraPos (+0x380) and ORs 8
//   (UPDATE_FLAG_CAMERA_POS) into UpdateFlags (+0x3D8).
// Identity: Ego_r.pdb + FableWin.pdb ?SetCameraPos@CShaderRenderManager@@QAEXABVC3DVector@@@Z (engine/CShaderRenderManager.h: CameraPos
//   +0x380, UPDATE_FLAG_CAMERA_POS); its caller CEngineCamera::RefreshD3DTransforms (0x00B2FC50) passes the camera position. Was the
//   stand-in ?CShaderRenderManager_SetFogColour (a __fastcall free function on a padded struct), and 0x00B2FC50 bound this address as
//   ?SetFogColour@CShaderRenderManager@@QAEXABVCRGBFloatColour@@@Z, the PDB spelling of 0x009886C0 (kit B_FOGSET_1, which follows this one).
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_C2DBOXF
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DBoxF.h"
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::SetCameraPos(const C3DVector& position)
{
    CameraPos = position;
    UpdateFlags |= UPDATE_FLAG_CAMERA_POS;
}
