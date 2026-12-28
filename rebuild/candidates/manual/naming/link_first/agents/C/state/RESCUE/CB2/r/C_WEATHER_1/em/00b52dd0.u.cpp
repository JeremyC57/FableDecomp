// CEngineWeatherRenderer::ClipBoxToCamera(const C3DVector& pos, float radius) const -- a weather box whose centre lies further than radius plus its
//   smallest span from the camera, or whose span matrix the camera clips, is WEATHER_BOX_CLIPPED.
// Leaf: ?ClipBoxToCamera@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@M@Z
// Inline-budget: FABLE_FORCEINLINE for CEngineMap::MapHasDataAtPoint, CEngineMap::PeekLandscapeHeight and CEngineWorldMap::GetMap(x, y)
//   (FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE, set by this file only) -- ClipBoxToLandscape 0x00B52DD0 expands all three at every site
//   (0x00B52E73..0x00B53F22). Plain C++ leaves calls there (562 bytes differ). No /d2inlT<N> does it for the file: tried 60, 93, 100, 120,
//   150, 200, 250, 304, 400, 507, 700, 1000, 1300 without a forced inline (ClipBoxToLandscape differs each time) and 93, 118, 150, 507,
//   1000, 1300 with only the two forced CEngineWorldMap members of the header: 1000 and 1300 give ClipBoxToLandscape, but from 118 on
//   RenderRain 0x00B54890 and RenderSnow 0x00B54E30 expand helpers that retail calls. The three functions stay in one file: without the
//   body of ClipBoxToLandscape in it RenderRain and RenderSnow differ in 27 bytes each. Smallest set: leaving out any one of the five
//   forced members makes ClipBoxToLandscape differ.
// Retail-asm: bare `fld ; fistp dword ptr ; fild` blocks of the shared helpers in ClipBoxToLandscape: engine/GFFloatToLongFloor.h at 0x00B52E22,
//   0x00B52E56, 0x00B5326F, 0x00B536F0; engine/GFFloatToLongCeil.h at 0x00B532A3, 0x00B536BC, 0x00B53B09, 0x00B53B3D; engine/GFFloatToLongNear.h
//   (CEngineMap::QuantiseLandscapeHeight) at 0x00B53231, 0x00B5367E, 0x00B53ACB, 0x00B53F1F. Each helper header has the proof that no VC7.1 C++
//   spelling emits a bare dword fistp. No asm of its own in this file.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B51F60, 292 bytes.
// File: engine_weather_renderer.cpp (FableWin.pdb), six functions in the order of its lines: ClipBoxToCamera 915-933, ClipBoxToLandscape 938-979
//   (0x00B52DD0), ClipBoxToWeatherMaskSphere 984-997 (0x00B52090), SetCommonParticleShaderConstants 1156-1169 (0x00B52160), RenderRain 1200-1282
//   (0x00B54890), RenderSnow 1308-1385 (0x00B54E30). The other five rows include this file. RenderRainBox, RenderSnowBox and the rest of the original
//   file have rows of their own.
// Identity (two sources): Ego_r.pdb / FableWin.pdb, names of the functions, parameters and globals (NEngineInternal::GP..). The enumerator names
//   WEATHER_BOX_VISIBLE (0) / WEATHER_BOX_CLIPPED (1) are descriptive: no PDB has the enumerators of EWeatherBoxVisible.
#include "fable_compiler.h"
// vector<C3DVector>::_M_insert_overflow stays visible (RenderRain and RenderSnow differ with a declaration only); these two give it the bytes of 0x0066E370.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEWEATHERRENDERER
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_BUFFERS
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERRAIN
#define FABLE_RETAIL_CENGINEWEATHERSETTINGS_TAIL
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CGRAPHICINFO_GETVOLUMETEXTURE
#define FABLE_RETAIL_CGRAPHICINFO_GETBANK_PRIVATE
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_VOLUMETEXTURE_INLINE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_NONHOMOGENOUS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENVIRONMENTDEF_PARENT
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#define FABLE_RETAIL_CENGINECAMERA_CLIPBOX
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_CLIPBODIES
#define FABLE_RETAIL_CENGINEMAP_PEEK
#define FABLE_RETAIL_CENGINEMAP_PEEK_BODIES
#define FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE
#define FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP_DRAW
#define FABLE_RETAIL_CENGINEWORLDMAP
#define FABLE_RETAIL_CENGINEWORLDMAP_GETMAPXY
#define FABLE_RETAIL_CENGINEWORLDMAP_PEEKLANDSCAPE
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERSNOW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CRENDERSTATEMANAGER_POINTSPRITE_INLINE
#define FABLE_RETAIL_CENGINEENVIRONMENT
#define FABLE_RETAIL_CENGINEENVIRONMENT_WIND
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER_GETVIEWPORT
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CEngineWeatherRenderer.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGraphicInfo.h"
#include "engine/CVolumeTexture.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CEngineEnvironment.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CEnvironmentDef.h"
#include "engine/CArray.h"
#include "engine/CEngineCamera.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/CEngineMap.h"
#include "engine/CEngineWorldMap.h"
#include "engine/CIDrawMap.h"
#include "engine/GFFloatToLongFloor.h"
#include "engine/GFFloatToLongCeil.h"
extern "C" double __cdecl sqrt(double value);
#pragma intrinsic(sqrt)
#define WEATHER_MIN(a, b) ((a) < (b) ? (a) : (b))

namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }        // 0x01436E98
namespace NEngineInternal { extern CRenderManager* GPRenderManager; }                  // 0x01436E18
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; }      // 0x01436E14
namespace NEngineInternal { extern const CEnvironmentDef* GPEnvironmentDef; }   // 0x01436E24 ?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B (Ego_r.pdb + FableWin.pdb)
namespace NEngineInternal { extern CEngineEnvironment* GPEngineEnvironment; }                             // 0x01436E48
namespace NEngineInternal { extern CDisplayManager* GPDisplayManager; }                // 0x01436E1C ?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A (Ego_r.pdb + FableWin.pdb)

inline const CGraphicInfo* CGraphicDataBank::PeekGraphic(unsigned long index) const
{
    return index < GraphicList.size() ? &GraphicList[index] : 0;
}
FABLE_FORCEINLINE const CGraphicInfoFrame* CGraphicDataBank::PeekGraphicInfoFrame(unsigned long graphic, unsigned long frame) const
{
    return PeekGraphic(graphic) ? PeekGraphic(graphic)->PeekInfoFrame(frame) : 0;
}

namespace NEngineInternal { extern CEngineCamera* GPCamera; }                          // 0x01436EA0

CEngineWeatherRenderer::EWeatherBoxVisible CEngineWeatherRenderer::ClipBoxToCamera(const C3DVector& pos, float radius) const
{
    const CEngineCamera* camera = NEngineInternal::GPCamera;
    float box_radius = WEATHER_MIN(WEATHER_MIN(Settings.ParticleBoxSpan.X, Settings.ParticleBoxSpan.Y), Settings.ParticleBoxSpan.Z);
    float x = camera->PeekCameraPos().X - pos.X, y = camera->PeekCameraPos().Y - pos.Y, z = camera->PeekCameraPos().Z - pos.Z;
    float squared = y * y;
    squared += z * z;
    squared += x * x;
    if (sqrt(squared) - box_radius <= radius) {
        CMatrix3x4 box;
        box.E11 = Settings.ParticleBoxSpan.X;
        box.E22 = Settings.ParticleBoxSpan.Y;
        box.E33 = Settings.ParticleBoxSpan.Z;
        box.E12 = 0; box.E13 = 0; box.E21 = 0; box.E23 = 0; box.E31 = 0; box.E32 = 0;
        box.E41 = pos.X; box.E42 = pos.Y; box.E43 = pos.Z;
        if (camera->ClipBox(box))
            return WEATHER_BOX_VISIBLE;
    }
    return WEATHER_BOX_CLIPPED;
}

CEngineWeatherRenderer::EWeatherBoxVisible CEngineWeatherRenderer::ClipBoxToLandscape(const C3DVector& box_centre) const
{
    const float half_side_x = Settings.ParticleBoxSpan.X * 0.5f;
    const float half_side_y = Settings.ParticleBoxSpan.Y * 0.5f;
    const float half_side_z = Settings.ParticleBoxSpan.Z * 0.5f;
    const float test_z = box_centre.Z + half_side_z;
    long test_pos_x = GFFloatToLongFloor(box_centre.X - half_side_x);
    long test_pos_y = GFFloatToLongFloor(box_centre.Y - half_side_y);
    if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(test_pos_x, test_pos_y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(test_pos_x, test_pos_y) < test_z)
    {
        return WEATHER_BOX_VISIBLE;
    }
    test_pos_x = GFFloatToLongFloor(box_centre.X - half_side_x);
    test_pos_y = GFFloatToLongCeil(box_centre.Y + half_side_y);
    if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(test_pos_x, test_pos_y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(test_pos_x, test_pos_y) < test_z)
    {
        return WEATHER_BOX_VISIBLE;
    }
    test_pos_x = GFFloatToLongCeil(box_centre.X + half_side_x);
    test_pos_y = GFFloatToLongFloor(box_centre.Y - half_side_y);
    if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(test_pos_x, test_pos_y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(test_pos_x, test_pos_y) < test_z)
    {
        return WEATHER_BOX_VISIBLE;
    }
    test_pos_x = GFFloatToLongFloor(box_centre.X - half_side_x);
    test_pos_y = GFFloatToLongCeil(box_centre.Y + half_side_y);
    if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(test_pos_x, test_pos_y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(test_pos_x, test_pos_y) < test_z)
    {
        return WEATHER_BOX_VISIBLE;
    }
    return WEATHER_BOX_CLIPPED;
}

CEngineWeatherRenderer::EWeatherBoxVisible CEngineWeatherRenderer::ClipBoxToWeatherMaskSphere(const C3DVector& pos) const
{
    float box_radius = (float)sqrt(GetBoxBoundingSphereRadiusSquared());
    for (long i = 0; i < 3; ++i) {
        const C3DBoundingSphere& sphere = WeatherMaskList[i].BSphere;
        if ((pos - sphere.GetCenter()).GetMagnitude() < box_radius + sphere.Radius)
            return WEATHER_BOX_CLIPPED;
    }
    return WEATHER_BOX_VISIBLE;
}

void CEngineWeatherRenderer::SetCommonParticleShaderConstants(long& index)
{
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(index++, Settings.ParticleBoxSpan.X, Settings.ParticleBoxSpan.Y, Settings.ParticleBoxSpan.Z, 8388608.0f);
    for (long m = 0; m < 3; ++m) {
        const CMatrix3x4& transform = WeatherMaskList[m].InvTransform;
        NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(index++, transform.E11, transform.E21, transform.E31, transform.E41);
        NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(index++, transform.E12, transform.E22, transform.E32, transform.E42);
        NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(index++, transform.E13, transform.E23, transform.E33, transform.E43);
        NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(index++, WeatherMaskList[m].BBox.PeekMinCoord(), 0.0f);
        NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(index++, WeatherMaskList[m].BBox.PeekMaxCoord(), 0.0f);
    }
}

void CEngineWeatherRenderer::RenderRain(const CEngineComponentRenderParams& params)
{
    CRenderStateScopedCaptureBlock capture;
    CVolumeTexture* texture;
    if (!NEngineInternal::GPResourceManager->PeekGraphicBank((EGraphicBankNo)0)->PeekGraphic(NEngineInternal::GPEnvironmentDef->RainTexturePC)->GetVolumeTexture(&texture, 0))
        return;
    NEngineInternal::GPRenderManager->AttachVolumeTextureToStage(0, texture);
    NEngineInternal::GPRenderManager->SelectVertexBuffer(0, &RainVertexBuffer);
    NEngineInternal::GPRenderManager->SelectIndexBuffer(&RainIndexBuffer, 0);

    const CMatrix3x4& view = NEngineInternal::GPCamera->PeekNonHomogenousViewTransform();
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(1, view.E11, view.E21, view.E31, view.E41);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(2, view.E12, view.E22, view.E32, view.E42);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(3, view.E13, view.E23, view.E33, view.E43);
    const CMatrix3x4& inverse = NEngineInternal::GPCamera->PeekInverseNonHomogenousViewTransform();
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(4, inverse.E11, inverse.E21, inverse.E31, inverse.E41);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(5, inverse.E12, inverse.E22, inverse.E32, inverse.E42);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(6, inverse.E13, inverse.E23, inverse.E33, inverse.E43);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(7, Settings.RainDropSize.X,
        (Settings.RainDropSize.Y - Settings.RainDropMinSize.Y) * Settings.CurrentRainStrength + Settings.RainDropMinSize.Y,
        Settings.RainFadeEnd / (Settings.RainFadeStart - Settings.RainFadeEnd) + 1.0f,
        1.0f / (Settings.RainFadeEnd - Settings.RainFadeStart));
    long constant = 9;
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(8, Settings.WindVector.X * Settings.RainWindSpeedMultiplier,
        Settings.WindVector.Y * Settings.RainWindSpeedMultiplier, Settings.WindVector.Z * Settings.RainWindSpeedMultiplier, Settings.RainTimePassed);
    SetCommonParticleShaderConstants(constant);
    for (long set = 0; set < 5; ++set)
        NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(constant++, Settings.RainWindFactors[(unsigned long)set % 5],
            Settings.RainSpeedFactors[(unsigned long)set % 5], Settings.RainMaxAlpha, 0.0f);

    float max_z = Settings.ParticleBoxSpan.Z * 5.0f;
    CArray<C3DVector> boxes;
    CArray<C3DVector> clipped_boxes;
    long level = 1;
    for (float z = Settings.ParticleBoxSpan.Z * -4.0f; z < max_z; z += Settings.ParticleBoxSpan.Z, ++level) {
        for (long i = 0; i < 81; ++i) {
            C3DVector pos(Settings.ParticleBoxPos[i].X, Settings.ParticleBoxPos[i].Y, Settings.ParticleBoxPos[i].Z + z);
            float radius = Settings.RainFadeEnd;
            EWeatherBoxVisible& visible = SavedBoxVisibility[i * level];
            if (!Settings.ParticleBoxLocked)
                visible = ClipBoxToCamera(pos, radius);
            if (visible != WEATHER_BOX_VISIBLE)
                continue;
            if (ClipBoxToLandscape(pos) != WEATHER_BOX_VISIBLE)
                continue;
            if (ClipBoxToWeatherMaskSphere(pos) == WEATHER_BOX_CLIPPED)
                clipped_boxes.push_back(pos);
            else
                boxes.push_back(pos);
        }
    }

    NEngineInternal::GPShaderRenderManager->ApplyPixelShader(RainParticlePixelShader);
    NEngineInternal::GPShaderRenderManager->ApplyVertexShader(RainParticleVertexShader, false);
    long count = boxes.size();
    for (long b = 0; b < count; ++b)
        RenderRainBox(boxes[b]);
    NEngineInternal::GPShaderRenderManager->ApplyVertexShader(RainParticleClippingVertexShader, false);
    long clipped_count = clipped_boxes.size();
    for (long c = 0; c < clipped_count; ++c)
        RenderRainBox(clipped_boxes[c]);
}

void CEngineWeatherRenderer::RenderSnow(const CEngineComponentRenderParams& params)
{
    CRenderStateScopedCaptureBlock capture;
    CGraphicFrame frame;
    long texture = NEngineInternal::GPEnvironmentDef->SnowTexture;
    if (!NEngineInternal::GPResourceManager->PeekGraphicBank((EGraphicBankNo)0)->PeekGraphicInfoFrame(texture, 0)->GetFrame(frame, 0, 0))
        return;
    NEngineInternal::GPRenderManager->AttachTextureToStage(3, frame.GetTexture());
    NEngineInternal::GPRenderManager->SelectVertexBuffer(0, &SnowVertexBuffer);
    NEngineInternal::GPRenderManager->SetPointSpriteEnable(true);
    NEngineInternal::GPRenderManager->SetPointScaleEnable(true);

    C3DVector wind = NEngineInternal::GPEngineEnvironment->GetClampedScaledCurrentWindVector(Settings.WeatherWindSpeedMultiplier,
        Settings.WeatherWindMinSpeed, Settings.WeatherWindMaxSpeed);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(1, wind.X * Settings.SnowWindSpeedMultiplier,
        wind.Y * Settings.SnowWindSpeedMultiplier, wind.Z * Settings.SnowWindSpeedMultiplier, Settings.SnowTimePassed);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(2,
        Settings.SnowFadeEnd / (Settings.SnowFadeStart - Settings.SnowFadeEnd) + 1.0f,
        1.0f / (Settings.SnowFadeEnd - Settings.SnowFadeStart), Settings.SnowMaxAlpha, 0.0f);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(3,
        (float)NEngineInternal::GPDisplayManager->GetViewport().GetHeight() * Settings.SnowflakeBaseSize,
        Settings.SnowflakeScaleOffset, Settings.SnowflakeScaleDistanceFactor, Settings.SnowflakeScaleDistanceSqrFactor);
    long constant = 5;
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(4, Settings.SnowflakeScaleMin, Settings.SnowflakeScaleMax, 0.0f, 0.0f);
    SetCommonParticleShaderConstants(constant);
    for (long set = 0; set < 5; ++set)
        NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(constant++, Settings.SnowWindFactors[set % 5],
            Settings.SnowSpeedFactors[set % 5], 0.0f, 0.0f);

    float max_z = Settings.ParticleBoxSpan.Z * 5.0f;
    CArray<C3DVector> boxes;
    CArray<C3DVector> clipped_boxes;
    long level = 1;
    for (float z = Settings.ParticleBoxSpan.Z * -4.0f; z < max_z; z += Settings.ParticleBoxSpan.Z, ++level) {
        for (long i = 0; i < 81; ++i) {
            C3DVector pos(Settings.ParticleBoxPos[i].X, Settings.ParticleBoxPos[i].Y, Settings.ParticleBoxPos[i].Z + z);
            float radius = Settings.SnowFadeEnd;
            EWeatherBoxVisible& visible = SavedBoxVisibility[i * level];
            if (!Settings.ParticleBoxLocked)
                visible = ClipBoxToCamera(pos, radius);
            if (visible != WEATHER_BOX_VISIBLE)
                continue;
            if (ClipBoxToLandscape(pos) != WEATHER_BOX_VISIBLE)
                continue;
            if (ClipBoxToWeatherMaskSphere(pos) == WEATHER_BOX_CLIPPED)
                clipped_boxes.push_back(pos);
            else
                boxes.push_back(pos);
        }
    }

    NEngineInternal::GPShaderRenderManager->ApplyPixelShader(SnowParticlePixelShader);
    NEngineInternal::GPShaderRenderManager->ApplyVertexShader(SnowParticleVertexShader, false);
    long count = boxes.size();
    for (long b = 0; b < count; ++b)
        RenderSnowBox(boxes[b]);
    NEngineInternal::GPShaderRenderManager->ApplyVertexShader(SnowParticleClippingVertexShader, false);
    long clipped_count = clipped_boxes.size();
    for (long c = 0; c < clipped_count; ++c)
        RenderSnowBox(clipped_boxes[c]);
}
