// CEngineWeatherRenderer::RenderSnowBox(const C3DVector& pos) -- hands the box position to the vertex shader and draws the snowflakes as points, their number by the present strength of the snow
// Leaf: ?RenderSnowBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B54210, 242 bytes (+ int3 padding), `ret 4`. Caller: RenderSnow 0x00B54E30.
// Name: private in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CShaderRenderManager::SetUserVertexShaderConstant 0x00989B00; from PrepareForRender(5), expanded: SetVSConstants 0x0098B930, UpdatePixelShader 0x00988A20, UpdatePixelShaderConstants 0x00989BF0, UpdateAmbient 0x00989760,
//   UpdateFogColour 0x009897C0, UpdateLightGlobals 0x0098A760, UpdateCombinedProjectionTransform 0x00988A50, UpdateCameraPos 0x00989700; __ftol2 0x00BFEA70, CRenderManagerCore::DrawCurrentBuffersAsPointList 0x00A0AE70.
// Classes: the shared headers.
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEWEATHERRENDERER
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_BUFFERS
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERRAIN
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERSNOW
#define FABLE_RETAIL_CRENDERMANAGERCORE_DRAWCURRENTBUFFERSASPOINTLIST
#define FABLE_RETAIL_CENGINEWEATHERSETTINGS_TAIL
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CEngineWeatherRenderer.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; extern CRenderManager* GPRenderManager; }   // 0x01436E14, 0x01436E18

void CEngineWeatherRenderer::RenderSnowBox(const C3DVector& pos)
{
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(0, pos.X, pos.Y, pos.Z, Settings.SnowWeighting);
    NEngineInternal::GPShaderRenderManager->PrepareForRender(5);
    NEngineInternal::GPRenderManager->DrawCurrentBuffersAsPointList(0, (long)(Settings.CurrentSnowStrength * 1024.0f));
}
