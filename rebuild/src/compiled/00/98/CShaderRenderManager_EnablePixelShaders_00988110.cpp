// CShaderRenderManager::EnablePixelShaders() -- enable the pixel shaders when the display manager reports version 1.0 or later
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00988110, 36 bytes.
// Name (round 7, NF53): the callee 0x009BEE00 is ?GetPixelShaderVersion@CDisplayManager@@QBEKXZ (Ego_r.pdb 0x00B23A80 / FableWin.pdb
//   0x03022F70; the landed self row 0x009BEE00 defines it so); the display manager pointer (+0x3A3C of the render manager) is now the
//   shared engine/CDisplayManager.h class (FABLE_RETAIL_CDISPLAYMANAGER_PIXELSHADERVERSION) instead of the local
//   CDisplayManagerPixelShaderView. The render-manager / shader-render-manager views are unchanged (header debt).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00988110 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
