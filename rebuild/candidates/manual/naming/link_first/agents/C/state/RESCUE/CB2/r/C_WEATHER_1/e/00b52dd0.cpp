// CEngineWeatherRenderer::ClipBoxToLandscape(const C3DVector& pos) const -- a weather box is clipped when the landscape under all four corners of its footprint lies at or above the box top (a corner without map data, or one whose landscape is below the top, leaves it visible)
// Leaf: ?ClipBoxToLandscape@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@@Z
// Inline-budget: FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE (engine/CEngineMap.h, engine/CEngineWorldMap.h) -- CEngineMap::MapHasDataAtPoint, CEngineMap::PeekLandscapeHeight and
//   CEngineWorldMap::GetMap(x, y) are expanded at all their calls here, as in Fable.exe; the limit of the compiler expands none or only some of them (3159, 4235 or 3022 bytes when one
//   of the three is left out, not 4489). The other functions of the file need the usual limit: with /d2inlT507 for the whole file RenderRain and RenderSnow differ.
// The file: engine_weather_renderer.cpp in the order of its lines in FableWin.pdb: ClipBoxToCamera 915-933 (0x00B51F60), ClipBoxToLandscape 938-979 (this row),
//   ClipBoxToWeatherMaskSphere 984-997 (0x00B52090), SetCommonParticleShaderConstants 1156-1169 (0x00B52160), RenderRain 1200-1282 (0x00B54890), RenderSnow 1308-1385 (0x00B54E30).
//   Those rows include this file.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B52DD0, 4489 bytes (0x00B52DD0..0x00B53F59; int3 padding before and after), thiscall, `ret 4`,
//   ebp frame 0x34 + ebx / esi / edi; the dead `pos` home [ebp+8] is reused in corner 4. Callers: RenderRain 0x00B54C65, RenderSnow 0x00B55395.
// Identity (two sources): Ego_r.pdb 0x009F3A70 / FableWin.pdb 0x02D3AF40 ?ClipBoxToLandscape@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@@Z
//   (private const; FableWin lists CEngineWorldMap::PeekLandscapeHeight 0x02D3B1F0 and MapHasDataAtPoint 0x02D3B260 right after it, retail
//   keeps their uncalled COMDATs in this TU at 0x00B566B0 / 0x00B56880). Enumerator names WEATHER_BOX_VISIBLE (0) / WEATHER_BOX_CLIPPED (1)
//   are descriptive (the PDB name sets carry no enumerators of EWeatherBoxVisible).
// Callees: CEngineMap::PeekLandscapeHeight 0x00B439C0 (out-of-line copy, called only from the four expanded neighbour paths:
//   0x00B531DD / 0x00B5362A / 0x00B53A77 / 0x00B53ECE), CIDrawMap::DrawBlockGetSizeZAt (vtable slot 5, `call [edx+14h]`). Global
//   NEngineInternal::GPEngineWorldMap 0x01436E8C (Ego_r.pdb, FableWin.pdb). Constants 0.5f 0x0122F59C, 128.0f 0x012571B0, 1/128 0x012A1F34, 0.0f 0x0122DEDC.
// Shape: the half extents X / Y are two float locals and the box top `pos.Z + Span.Z * 0.5f` a third (a C3DVector half takes a 12-byte frame
//   node: frame 0x38, grade 2); the four corners in retail's layout order (floor X, floor Y), (floor X, ceil Y), (ceil X, floor Y),
//   (ceil X, ceil Y), each `if (!MapHasDataAtPoint(x, y) || PeekLandscapeHeight(x, y) < top) return WEATHER_BOX_VISIBLE;`
//   (`fcomp [top] ; test ah,5 ; jnp` to the shared `xor eax,eax` exit). CEngineWorldMap::MapHasDataAtPoint returns CEngineMap's
//   if-return body as a setne value (0x00B52F7F..0x00B52F87, then 0x00B530D0 `test al,al`).
// Retail-asm: bare `fld ; fistp dword ptr ; fild` blocks of the shared helpers. GFFloatToLongFloor (engine/GFFloatToLongFloor.h) at 0x00B52E22..0x00B52E3C, 0x00B52E56..0x00B52E70, 0x00B5326F..0x00B53289,
//   0x00B536F0..0x00B5370A (`fld [v] ; fsub [half] ; fistp dword ptr [r] ; fild [r] ; fadd [one] ; fstp [n] ; mov eax,[v] ; cmp eax,[n] ;
//   jne ; inc dword ptr [r]`); GFFloatToLongCeil (engine/GFFloatToLongCeil.h) at 0x00B532A3..0x00B532BD, 0x00B536BC..0x00B536D6,
//   0x00B53B09..0x00B53B23, 0x00B53B3D..0x00B53B57 (`fadd [half]` / `fsub [one]` / `dec`); GFFloatToLongNear (QuantiseLandscapeHeight,
//   engine/GFFloatToLongNear.h) at 0x00B53231..0x00B53234, 0x00B5367E..0x00B53681, 0x00B53ACB..0x00B53ACE, 0x00B53F1F..0x00B53F22 (bare
//   `fld [v] ; fistp dword ptr [r]`). Each helper header carries the proof that no VC7.1 C++ spelling emits a bare dword fistp. Per-site attempts
//   (one fragment TU, cl 13.10.3077 /O2 and /O2 /QIfist; table probe/asm/result.tsv, spellings probe/asm/spell.tsv): Near sites 32 C++
//   spellings ((long)x, (int)x, (short)x, (long)(double)x, (long)(x + 0.5f), (long)floor(x + 0.5f), the magic-number add, (__int64)x, ...),
//   Floor sites 30 ((long)floor(x), floorf, (long)x with a compare fix-up, (long)(x - 0.5f) with retail's == fix-up written in C++, ...),
//   Ceil sites 31 (the ceil mirrors, -(long)floor(-x), ...): every one calls __ftol2 under /O2 and emits `fistp qword` under /QIfist,
//   never a bare `fistp dword`; 12 intrinsic spellings (_mm_cvtss_si32, _mm_cvttss_si32, _mm_cvt_ss2si, _mm_cvtt_ss2si, _mm_cvtsd_si32,
//   _mm_cvttsd_si32, _mm_cvtps_pi32, _mm_cvttps_pi32, _mm_cvtps_epi32, _mm_cvttps_epi32 + two biased forms) emit cvtss2si / cvttss2si /
//   cvtsd2si / cvttsd2si / cvtps2pi / cvttps2pi / cvtps2dq / cvttps2dq. So the shared helpers stay (ASM_RULES step 2).
#include "fable_compiler.h"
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
#define FABLE_RETAIL_CENGINEMAP_GPENGINEWORLDMAP   // 0x01436E8C ?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A (Ego_r.pdb + FableWin.pdb): the header bodies and this row read the PDB spelling
#define FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP_DRAW
#define FABLE_RETAIL_CENGINEWORLDMAP
#define FABLE_RETAIL_CENGINEWORLDMAP_GETMAPXY
#define FABLE_RETAIL_CENGINEWORLDMAP_PEEKLANDSCAPE
#define FABLE_RETAIL_CENGINEMAP_MAPHASDATA_IFRETURN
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
// Naming (NF481 gen): 0x01436E48 ?GPEngineEnvironment@NEngineInternal@@3PAVCEngineEnvironment@@A (was ?g_pEngineEnvironment_01436e48@@3PAVCEngineEnvironment@@A, DATA)
class CEngineEnvironment;  // NF481: forward declaration
namespace NEngineInternal { extern CEngineEnvironment * GPEngineEnvironment; }  /* NF481: PDB declaration (bodiless, r3) */                             // 0x01436E48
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

CEngineWeatherRenderer::EWeatherBoxVisible CEngineWeatherRenderer::ClipBoxToLandscape(const C3DVector& pos) const
{
    float halfX = Settings.ParticleBoxSpan.X * 0.5f;
    float halfY = Settings.ParticleBoxSpan.Y * 0.5f;
    float top = pos.Z + Settings.ParticleBoxSpan.Z * 0.5f;
    {
        long x = GFFloatToLongFloor(pos.X - halfX);
        long y = GFFloatToLongFloor(pos.Y - halfY);
        if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(x, y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(x, y) < top)
            return WEATHER_BOX_VISIBLE;
    }
    {
        long x = GFFloatToLongFloor(pos.X - halfX);
        long y = GFFloatToLongCeil(pos.Y + halfY);
        if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(x, y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(x, y) < top)
            return WEATHER_BOX_VISIBLE;
    }
    {
        long x = GFFloatToLongCeil(pos.X + halfX);
        long y = GFFloatToLongFloor(pos.Y - halfY);
        if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(x, y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(x, y) < top)
            return WEATHER_BOX_VISIBLE;
    }
    {
        long x = GFFloatToLongCeil(pos.X + halfX);
        long y = GFFloatToLongCeil(pos.Y + halfY);
        if (!NEngineInternal::GPEngineWorldMap->MapHasDataAtPoint(x, y) || NEngineInternal::GPEngineWorldMap->PeekLandscapeHeight(x, y) < top)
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
