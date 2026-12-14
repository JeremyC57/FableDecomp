// Leaf: ?EnablePixelShaders@CShaderRenderManager@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CDISPLAYMANAGER_PIXELSHADERVERSION
#include "engine/C2DBoxF.h"
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CRenderManager.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"

void CShaderRenderManager::EnablePixelShaders()
{
    if (RenderManager->GetDisplayManager().GetPixelShaderVersion() >= 1000)
        PixelShadersEnabled = true;
}
