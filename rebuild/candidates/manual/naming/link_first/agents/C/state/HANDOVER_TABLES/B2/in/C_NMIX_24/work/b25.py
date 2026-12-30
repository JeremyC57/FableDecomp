from b3 import *
W='''#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEWEATHERRENDERER
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_BUFFERS
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERRAIN
%s#define FABLE_RETAIL_CENGINEWEATHERSETTINGS_TAIL
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CEngineWeatherRenderer.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; extern CRenderManager* GPRenderManager; }   // 0x01436E14, 0x01436E18

'''
C='''// Callees: CShaderRenderManager::SetUserVertexShaderConstant 0x00989B00; from PrepareForRender(5), expanded: SetVSConstants 0x0098B930, UpdatePixelShader 0x00988A20, UpdatePixelShaderConstants 0x00989BF0, UpdateAmbient 0x00989760,
//   UpdateFogColour 0x009897C0, UpdateLightGlobals 0x0098A760, UpdateCombinedProjectionTransform 0x00988A50, UpdateCameraPos 0x00989700; __ftol2 0x00BFEA70, CRenderManagerCore::%s.
// Classes: the shared headers.
'''
wr('00b54100','''// CEngineWeatherRenderer::RenderRainBox(const C3DVector& pos) -- hands the box position to the vertex shader and draws the rain particles as triangles, their number by the present strength of the rain
// Leaf: ?RenderRainBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B54100, 262 bytes (+ int3 padding), `ret 4`. Caller: RenderRain 0x00B54890.
// Name: Ego_r.pdb, private.
'''+C%'DrawCurrentBuffersAsIndexedTris 0x00A0AC60'+W%''+'''void CEngineWeatherRenderer::RenderRainBox(const C3DVector& pos)
{
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(0, pos.X, pos.Y, pos.Z, Settings.RainVolumeDepthSelectMultiplier);
    NEngineInternal::GPShaderRenderManager->PrepareForRender(5);
    NEngineInternal::GPRenderManager->DrawCurrentBuffersAsIndexedTris(0, (long)(Settings.CurrentRainStrength * 512.0f), 0, (long)(Settings.CurrentRainStrength * 256.0f));
}''')
wr('00b54210','''// CEngineWeatherRenderer::RenderSnowBox(const C3DVector& pos) -- hands the box position to the vertex shader and draws the snowflakes as points, their number by the present strength of the snow
// Leaf: ?RenderSnowBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B54210, 242 bytes (+ int3 padding), `ret 4`. Caller: RenderSnow 0x00B54E30.
// Name: Ego_r.pdb, private.
'''+C%'DrawCurrentBuffersAsPointList 0x00A0AE70'+W%'#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERSNOW\n#define FABLE_RETAIL_CRENDERMANAGERCORE_DRAWCURRENTBUFFERSASPOINTLIST\n'+'''void CEngineWeatherRenderer::RenderSnowBox(const C3DVector& pos)
{
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(0, pos.X, pos.Y, pos.Z, Settings.SnowWeighting);
    NEngineInternal::GPShaderRenderManager->PrepareForRender(5);
    NEngineInternal::GPRenderManager->DrawCurrentBuffersAsPointList(0, (long)(Settings.CurrentSnowStrength * 1024.0f));
}''')
t=ro('00ae7530')
wr('00ae7530','''// std::__uninitialized_copy(const C3DGroup2* first, const C3DGroup2* last, C3DGroup2* result, const std::__false_type&) -- STLport 4.6 _uninitialized.h: copy-constructs [first, last) into the raw storage at result and returns its end
// Leaf: ??$__uninitialized_copy@PBVC3DGroup2@@PAV1@@std@@YIPAVC3DGroup2@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE7530, 54 bytes, __fastcall, `ret 8`.
// Callees: vector<C3DVertexBlend2>'s copy constructor 0x00AE5D80, from the implicit copy constructor of C3DGroup2. Callers: vector<C3DGroup2>::operator= and its _M_allocate_and_copy.
// Form: the shared container's template, instantiated; its sister for `C3DGroup2*` is 0x00AE7480.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY           // 0x00AE5D80
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_C3DGROUP2
#include "stlport/fable_containers.h"
#include "engine/C3DGroup2.h"
template C3DGroup2* std::__uninitialized_copy<const C3DGroup2*, C3DGroup2*>(const C3DGroup2*, const C3DGroup2*, C3DGroup2*, const std::__false_type&);''')
