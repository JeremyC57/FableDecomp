// CEngineLightingManager::SetupDefaultFogStates() -- load the current theme channel's fog into the renderer: the linear fog range as a camera-space transform row (the view matrix times a z-to-fog matrix, first column), linear fog table/vertex mode, the packed fog colour render state, the fog alpha broadcast into the shader constant block, and the float fog colour
// Leaf: ?SetupDefaultFogStates@CEngineLightingManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B47630, length 848 bytes, plain `ret`.
// Callees: CShaderRenderManager::SetFogTransform(const C4DVector&) @ 0x00988600 (copies into +0x370; catalogued as a second
//   SetFogColour), CShaderRenderManager::SetFogColour(const CRGBFloatColour&) @ 0x009886C0, _ftol @ 0x00BFEA70.
// Globals: shader render manager @ 0x01436E14, render-state manager @ 0x01436E18 (tracked states as the landed EnableFog
//   0x00B46890: fog colour +0x2958, fog modes +0x29A8 / +0x29BC), engine camera @ 0x01436EA0 (NoScaleViewTransform +0x114),
//   the fog-mode default @ 0x01396F58 (3, D3DFOG_LINEAR), 1.0f @ 0x0122DED8, 255.0f @ 0x01230014.
// Layout: this+0x3c is the theme-channel vector's first pointer (CThemeChannel: FogColour +0x40, FogStartZ +0x50, FogEndZ +0x54).
// Shape: three inline SetState calls on the render-state manager (fog table mode, fog vertex mode = the global default, then
//   the packed fog colour): the manager and the value are re-read from their globals for every call, each tail-merges into the
//   next call's compare. SetState is a `static __forceinline` with the MANAGER PARAMETER AFTER THE VALUE
//   (`SetState(state, value, mgr)`): VC7.1 emits the live-range copies in parameter order, so retail's
//   `mov ecx,esi ; mov edi,edx` (manager copy before the value copy) needs the manager parameter to follow the value. The
//   thiscall member form (EnableFog's) and a `(mgr, state, value)` static put the value copy first (2 swapped movs).
// B1 (kit B_FOGSET_1): the row now takes its classes from the shared headers (engine/CEngineLightingManager.h with its CThemeChannel
//   array, CEngineCamera.h, CMatrix3x4.h's 12-float constructor and PreMultiply as the sibling 0x00B451D0, CShaderRenderManager.h with
//   the PDB SetFogTransform / SetFogColour const-reference members and the inline SetPixelShaderConstant for the fog parameters,
//   table index 3 = +0x30), so the calls bind the spellings 0x00988600 / 0x009886C0 define (the old local model bound pointer
//   spellings no row defined). Code unchanged (LEAFEQ, RELOCATION_MATCH).
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_PREMULTIPLY
#define FABLE_RETAIL_CENGINECAMERA
#define FABLE_RETAIL_CENGINECAMERA_NOSCALEVIEWTRANSFORM
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CRENDERSTATEMANAGER_SETFOGMODE_INLINE
#define FABLE_RETAIL_CRENDERSTATEMANAGER_SETFOGVERTEXMODE_INLINE
#include "engine/C4DVector.h"
#include "engine/CRGBFloatColour.h"
#include "engine/CMatrix3x4.h"
#include "engine/CEngineCamera.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CRenderManager.h"

namespace NEngineInternal { extern CEngineCamera* GPCamera; }                  // 0x01436EA0
namespace NEngineInternal { extern CRenderManager* GPRenderManager; }          // 0x01436E18
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; }   // 0x01436E14

void CEngineLightingManager::SetupDefaultFogStates()
{
    {
    float scale = 1.0f / (ThemeChannels[0].FogEndZ - ThemeChannels[0].FogStartZ);
    CMatrix3x4 fog(0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f,
                   scale, 0.0f, 0.0f,
                   -(scale * ThemeChannels[0].FogStartZ), 0.0f, 0.0f);
    fog.PreMultiply(NEngineInternal::GPCamera->NoScaleViewTransform);
    C4DVector transform(fog.E11, fog.E21, fog.E31, fog.E41);
    NEngineInternal::GPShaderRenderManager->SetFogTransform(transform);
    }
    NEngineInternal::GPRenderManager->SetFogVertexMode(FOG_MODE_NONE);
    NEngineInternal::GPRenderManager->SetFogMode(FOG_MODE_NONE);
    CRGBFloatColour colour = ThemeChannels[0].FogColour;
    unsigned long packed = (((((long)(colour.A * 255.0f) << 8) | (long)(colour.R * 255.0f)) << 8 |
                             (long)(colour.G * 255.0f)) << 8) | (long)(colour.B * 255.0f);
    NEngineInternal::GPRenderManager->SetFogColour(packed);
    NEngineInternal::GPShaderRenderManager->SetPixelShaderConstant(3, C4DVector(colour.A, colour.A, colour.A, colour.A));
    NEngineInternal::GPShaderRenderManager->SetFogColour(colour);
}