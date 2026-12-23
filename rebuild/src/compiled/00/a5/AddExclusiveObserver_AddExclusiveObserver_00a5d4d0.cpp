// CShaderResource::Initialise(CShaderRenderManager& manager) -- keep the shader render manager that owns this resource
// Leaf: ?Initialise@CShaderResource@@AAEXAAVCShaderRenderManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5D4D0, 10 bytes: the argument stored at +0x14, `ret 4`.
// Name: Ego_r.pdb and FableWin.pdb, private. Callers: CShaderRenderManager::Initialise 0x0098ACF0 and CreateResource 0x0098B860.
// Member: Ego_r.pdb CShaderResource::ShaderRenderManager (+0x18 there; the CArray before it is 4 bytes shorter in retail).
#define FABLE_RETAIL_CSHADERRESOURCE_MANAGER_MEMBER
#include "engine/CShaderResource.h"

void CShaderResource::Initialise(CShaderRenderManager& manager)
{
    ShaderRenderManager = &manager;
}
