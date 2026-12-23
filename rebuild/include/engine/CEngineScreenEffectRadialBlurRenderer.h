// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CENGINESCREENEFFECTRADIALBLURRENDERER
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#ifndef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER
#define FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER
#endif
#ifndef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_MEMBERS
#endif
#endif
#ifndef FABLE_ENGINE_CENGINESCREENEFFECTRADIALBLURRENDERER_H
#define FABLE_ENGINE_CENGINESCREENEFFECTRADIALBLURRENDERER_H
#ifdef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER
// Retail branch (chunk 731, 2026-11-03): RTTI .?AVCEngineScreenEffectRadialBlurRenderer@@ (vtable 0x012A2658) : CEngineComponent (+0x0); sizeof 0x22C from
// CEngine::Initialise 0x00B26360 (`new` of 0x22C bytes before the constructor call). Constructor ??0CEngineScreenEffectRadialBlurRenderer@@QAE@ABVCEngineInit@@@Z 0x00B5C460 and
// the PeekSceneFilterFlags override (?PeekSceneFilterFlags@CEngineScreenEffectRadialBlurRenderer@@UBEKXZ): Ego_r.pdb / FableWin.pdb. Own members are
// not modelled yet (one opaque block; the generated Ego_r model below lists their names).
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#include "rebuild_abi.h"
#include "engine/CEngineComponent.h"
class CEngineInit;
#ifdef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_MEMBERS
// Retail opt-in (chunk 892, rows 0x00B5E0F0 ApplyRadialBlur / landed twin 0x00B5E700 ShowBlurTexture): the own members in Ego_r.pdb
// order and names (struct_layouts_egor.tsv; no STLport member, so the Ego_r offsets are retail's: 0x00B5E0F0 reads
// CurrentParameters.Fade +0x1B4, writes TextureToBackBufferVerts[i].DiffuseColour +0x11C.., applies ScreenCopyVertexShader +0x20 /
// TextureDiffusePixelShader +0x48 and draws BlurTexture256_2 +0x10; 0x00B5E700 reads ShowDebug +0x1C4 and BlurToBackBufferVerts
// +0x1CC). The nested CParameters (0x28 bytes, ten floats) is Ego_r's `CParameters`. Methods: Ego_r.pdb / FableWin.pdb spellings
// (?ApplyRadialBlur@CEngineScreenEffectRadialBlurRenderer@@AAEXXZ, ?ShowBlurTexture@CEngineScreenEffectRadialBlurRenderer@@AAEXXZ,
// both private).
#ifndef FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER
#endif
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
#include "engine/CTVertexColTex1.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
class CTexture;
#ifdef FABLE_RETAIL_VT_CENGINESCREENEFFECTRADIALBLURRENDERER
class CCharString;
class CEngineComponentRenderParams;
class CEngineVideoOptionsDef;
#endif
class CEngineScreenEffectRadialBlurRenderer : public CEngineComponent {
#ifdef FABLE_RETAIL_VT_CENGINESCREENEFFECTRADIALBLURRENDERER
public:
    virtual ~CEngineScreenEffectRadialBlurRenderer();                                                                        // slot 0 0x00B5EB00
    virtual void Render(const CEngineComponentRenderParams&);                                                                // slot 4 0x00B5EA30
    virtual CCharString GetConsoleEnableFunctionName();                                                                      // slot 9 0x00B5EAD0
    virtual void OnReleaseDefaultPoolResources();                                                                            // slot 11 0x00B5BD00
    virtual bool SetEffectQuality(const CEngineVideoOptionsDef&);                                                            // slot 13 0x00B5BFD0
private:
#endif
public:
    class CParameters {                                      // 0x28 bytes (Ego_r.pdb)
    public:
        float ThresholdR;                                    // +0x00
        float ThresholdG;                                    // +0x04
        float ThresholdB;                                    // +0x08
        float IntensityR;                                    // +0x0c
        float IntensityG;                                    // +0x10
        float IntensityB;                                    // +0x14
        float Length;                                        // +0x18
        float Fade;                                          // +0x1c
        float Range;                                         // +0x20
        float Twist;                                         // +0x24
    };
    CEngineScreenEffectRadialBlurRenderer(const CEngineInit&); // 0x00B5C460 ??0CEngineScreenEffectRadialBlurRenderer@@QAE@ABVCEngineInit@@@Z
    virtual unsigned long PeekSceneFilterFlags() const;
#ifdef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_SETDEFAULTPARAMS
    // NF57 opt-in (row 0x00B5C460, the constructor's last call): Ego_r.pdb 0x00A0DD80 / FableWin.pdb 0x02D1C070
    // ?SetDefaultParams@CEngineScreenEffectRadialBlurRenderer@@QAEXXZ, out of line at 0x00B5BBC0 (it stores the CurrentParameters defaults).
    void SetDefaultParams();
#endif
#ifdef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_SETEFFECTQUALITY
    // NF57 opt-in (row 0x00B5BFD0): Ego_r.pdb 0x00A0E040 / FableWin.pdb ?SetEffectQuality@CEngineScreenEffectRadialBlurRenderer@@UAE_NABVCEngineVideoOptionsDef@@@Z;
    // retail vtable 0x012A2658 slot 13, the first slot after CEngineComponent's thirteen. No layout change.
#ifndef FABLE_RETAIL_VT_CENGINESCREENEFFECTRADIALBLURRENDERER
    virtual bool SetEffectQuality(const class CEngineVideoOptionsDef& options);
#endif
#endif
#ifdef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_RENDER
    // NF172 opt-in (row 0x00B5EA30): Ego_r.pdb / FableWin.pdb ?Render@CEngineScreenEffectRadialBlurRenderer@@UAEXABVCEngineComponentRenderParams@@@Z
    // (the CEngineComponent::Render override) and the private helpers it calls, ?CaptureEnvironmentParameters@...@@AAEXXZ (0x00B5BD70) and
    // ?UpdateWorldPositionTracking@...@@AAE_NXZ (0x00B5C120). Declarations only.
#ifndef FABLE_RETAIL_VT_CENGINESCREENEFFECTRADIALBLURRENDERER
    virtual void Render(const class CEngineComponentRenderParams& params);   // 0x00B5EA30
#endif
private:
    void CaptureEnvironmentParameters();                     // 0x00B5BD70
    bool UpdateWorldPositionTracking();                      // 0x00B5C120
#endif
private:
    void ApplyRadialBlur();                                  // 0x00B5E0F0 ?ApplyRadialBlur@CEngineScreenEffectRadialBlurRenderer@@AAEXXZ
    void ShowBlurTexture();                                  // 0x00B5E700 ?ShowBlurTexture@CEngineScreenEffectRadialBlurRenderer@@AAEXXZ
#ifdef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_INITIALISETEXTURES
    // NF57 opt-in (q10421, row 0x00B5BF10): Ego_r.pdb 0x00A0DF80 / FableWin.pdb 0x02D1C750
    // ?InitialiseTextures@CEngineScreenEffectRadialBlurRenderer@@AAE_NXZ (private; retail order InitialiseTextures, SetEffectQuality = PDB order).
    bool InitialiseTextures();                               // 0x00B5BF10
#endif
#ifdef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_CAPTUREBACKBUFFER
    // Retail opt-in (wfE6, row 0x00B5CA70; acctB draft): Ego_r.pdb 0x00A0E550 / FableWin.pdb 0x02D1E360 ?CaptureBackBuffer@CEngineScreenEffectRadialBlurRenderer@@AAEXXZ (private).
    void CaptureBackBuffer();                                // 0x00B5CA70
#endif
    CTexture*       BlurTexture256_1;                        // +0x0c
    CTexture*       BlurTexture256_2;                        // +0x10
    long            BlurTextureHandle256_1;                  // +0x14
    long            BlurTextureHandle256_2;                  // +0x18
    long            DynamicTexturePageHandle;                // +0x1c
    CVertexShader   ScreenCopyVertexShader;                  // +0x20
    CVertexShader   RadialBlurVertexShader;                  // +0x28
    CPixelShader    ScreenCopyPixelShader;                   // +0x30
    CPixelShader    RadialBlurPixelShader;                   // +0x38
    CPixelShader    TextureOnlyPixelShader;                  // +0x40
    CPixelShader    TextureDiffusePixelShader;               // +0x48
    CTVertexColTex1 BackBufferToTextureVerts[4];             // +0x50
    CTVertexColTex1 Blur256ToBlur256Verts[4];                // +0xb0
    CTVertexColTex1 TextureToBackBufferVerts[4];             // +0x110
    C2DVector       BlurCenter;                              // +0x170
    C2DVector       AreaCenter;                              // +0x178
    C3DVector       BlurCenterWorldTrackPosition;            // +0x180
    C3DVector       AreaCenterWorldTrackPosition;            // +0x18c
    CParameters     CurrentParameters;                       // +0x198
    bool            AreaTrack3DPos;                          // +0x1c0
    bool            BlurTrack3DPos;                          // +0x1c1
    long            ShowDebug;                               // +0x1c4
    bool            EffectSupported;                         // +0x1c8
    bool            UseEnvironmentParameters;                // +0x1c9
    CTVertexColTex1 BlurToBackBufferVerts[4];                // +0x1cc
#ifdef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_RTTI_DECLS
    // Opt-in (NF319, 2026-11-23): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base CEngineComponent chain declares at the same slot (no new slot).
    // 0x00B5BD00 vtable 0x012A2658 slot 11: ?OnReleaseDefaultPoolResources@CEngineScreenEffectRadialBlurRenderer@@UAEXXZ (Ego_r.pdb + FableWin.pdb)
public:
#ifndef FABLE_RETAIL_VT_CENGINESCREENEFFECTRADIALBLURRENDERER
    virtual void OnReleaseDefaultPoolResources();                     // 0x00B5BD00
#endif
private:
#endif
#ifdef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_GETCONSOLEENABLEFUNCTIONNAME_DECL
    // Opt-in (NF321, 2026-11-23, row 0x00B5EAD0): Ego_r.pdb / FableWin.pdb
    // ?GetConsoleEnableFunctionName@CEngineScreenEffectRadialBlurRenderer@@UAE?AVCCharString@@XZ, the CEngineComponent override the retail
    // RTTI vftable placement names at 0x00B5EAD0. Declaration only.
public:
#ifndef FABLE_RETAIL_VT_CENGINESCREENEFFECTRADIALBLURRENDERER
    virtual CCharString GetConsoleEnableFunctionName();               // 0x00B5EAD0
#endif
private:
#endif
};
#else
class CEngineScreenEffectRadialBlurRenderer : public CEngineComponent {
public:
    CEngineScreenEffectRadialBlurRenderer(const CEngineInit&); // 0x00B5C460 ??0CEngineScreenEffectRadialBlurRenderer@@QAE@ABVCEngineInit@@@Z
    virtual unsigned long PeekSceneFilterFlags() const;
private:
    unsigned char _pad_0xc[0x220];              // +0xc members not modelled yet (Ego_r.pdb names; retail STLport sizes)
#ifdef FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER_GETCONSOLEENABLEFUNCTIONNAME_DECL
    // Opt-in (NF321, 2026-11-23, row 0x00B5EAD0): Ego_r.pdb / FableWin.pdb
    // ?GetConsoleEnableFunctionName@CEngineScreenEffectRadialBlurRenderer@@UAE?AVCCharString@@XZ, the CEngineComponent override the retail
    // RTTI vftable placement names at 0x00B5EAD0. Declaration only.
public:
    virtual CCharString GetConsoleEnableFunctionName();               // 0x00B5EAD0
private:
#endif
};
#endif
FABLE_STATIC_ASSERT_AT(86, sizeof(CEngineScreenEffectRadialBlurRenderer) == 0x22c);
#else // generated flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CEngineScreenEffectRadialBlurRenderer = 0x22c.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CTexture;

#pragma pack(push, 1)
class CEngineScreenEffectRadialBlurRenderer {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    CTexture*     BlurTexture256_1;                          // +0x0c
    CTexture*     BlurTexture256_2;                          // +0x10
    long          BlurTextureHandle256_1;                    // +0x14
    long          BlurTextureHandle256_2;                    // +0x18
    long          DynamicTexturePageHandle;                  // +0x1c
    unsigned char ScreenCopyVertexShader[0x8];               // +0x20 CVertexShader
    unsigned char RadialBlurVertexShader[0x8];               // +0x28 CVertexShader
    unsigned char ScreenCopyPixelShader[0x8];                // +0x30 CPixelShader
    unsigned char RadialBlurPixelShader[0x8];                // +0x38 CPixelShader
    unsigned char TextureOnlyPixelShader[0x8];               // +0x40 CPixelShader
    unsigned char TextureDiffusePixelShader[0x8];            // +0x48 CPixelShader
    unsigned char BackBufferToTextureVerts[0x60];            // +0x50 CTVertexColTex1[4]
    unsigned char Blur256ToBlur256Verts[0x60];               // +0xb0 CTVertexColTex1[4]
    unsigned char TextureToBackBufferVerts[0x60];            // +0x110 CTVertexColTex1[4]
    float         BlurCenter_X;                              // +0x170 C2DVector::X
    float         BlurCenter_Y;                              // +0x174 C2DVector::Y
    float         AreaCenter_X;                              // +0x178 C2DVector::X
    float         AreaCenter_Y;                              // +0x17c C2DVector::Y
    float         BlurCenterWorldTrackPosition_X;            // +0x180 C3DVector::X
    float         BlurCenterWorldTrackPosition_Y;            // +0x184 C3DVector::Y
    float         BlurCenterWorldTrackPosition_Z;            // +0x188 C3DVector::Z
    float         AreaCenterWorldTrackPosition_X;            // +0x18c C3DVector::X
    float         AreaCenterWorldTrackPosition_Y;            // +0x190 C3DVector::Y
    float         AreaCenterWorldTrackPosition_Z;            // +0x194 C3DVector::Z
    float         CurrentParameters_ThresholdR;              // +0x198 CParameters::ThresholdR
    float         CurrentParameters_ThresholdG;              // +0x19c CParameters::ThresholdG
    float         CurrentParameters_ThresholdB;              // +0x1a0 CParameters::ThresholdB
    float         CurrentParameters_IntensityR;              // +0x1a4 CParameters::IntensityR
    float         CurrentParameters_IntensityG;              // +0x1a8 CParameters::IntensityG
    float         CurrentParameters_IntensityB;              // +0x1ac CParameters::IntensityB
    float         CurrentParameters_Length;                  // +0x1b0 CParameters::Length
    float         CurrentParameters_Fade;                    // +0x1b4 CParameters::Fade
    float         CurrentParameters_Range;                   // +0x1b8 CParameters::Range
    float         CurrentParameters_Twist;                   // +0x1bc CParameters::Twist
    bool          AreaTrack3DPos;                            // +0x1c0
    bool          BlurTrack3DPos;                            // +0x1c1
    unsigned char _pad_0x1c2[0x2];                           // +0x1c2
    long          ShowDebug;                                 // +0x1c4
    bool          EffectSupported;                           // +0x1c8
    bool          UseEnvironmentParameters;                  // +0x1c9
    unsigned char _pad_0x1ca[0x2];                           // +0x1ca
    unsigned char BlurToBackBufferVerts[0x60];               // +0x1cc CTVertexColTex1[4]
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(149, sizeof(CEngineScreenEffectRadialBlurRenderer) == 0x22c);
FABLE_STATIC_ASSERT_AT(150, offsetof(CEngineScreenEffectRadialBlurRenderer, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(151, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurTexture256_1) == 0xc);
FABLE_STATIC_ASSERT_AT(152, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurTexture256_2) == 0x10);
FABLE_STATIC_ASSERT_AT(153, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurTextureHandle256_1) == 0x14);
FABLE_STATIC_ASSERT_AT(154, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurTextureHandle256_2) == 0x18);
FABLE_STATIC_ASSERT_AT(155, offsetof(CEngineScreenEffectRadialBlurRenderer, DynamicTexturePageHandle) == 0x1c);
FABLE_STATIC_ASSERT_AT(156, offsetof(CEngineScreenEffectRadialBlurRenderer, ScreenCopyVertexShader) == 0x20);
FABLE_STATIC_ASSERT_AT(157, offsetof(CEngineScreenEffectRadialBlurRenderer, RadialBlurVertexShader) == 0x28);
FABLE_STATIC_ASSERT_AT(158, offsetof(CEngineScreenEffectRadialBlurRenderer, ScreenCopyPixelShader) == 0x30);
FABLE_STATIC_ASSERT_AT(159, offsetof(CEngineScreenEffectRadialBlurRenderer, RadialBlurPixelShader) == 0x38);
FABLE_STATIC_ASSERT_AT(160, offsetof(CEngineScreenEffectRadialBlurRenderer, TextureOnlyPixelShader) == 0x40);
FABLE_STATIC_ASSERT_AT(161, offsetof(CEngineScreenEffectRadialBlurRenderer, TextureDiffusePixelShader) == 0x48);
FABLE_STATIC_ASSERT_AT(162, offsetof(CEngineScreenEffectRadialBlurRenderer, BackBufferToTextureVerts) == 0x50);
FABLE_STATIC_ASSERT_AT(163, offsetof(CEngineScreenEffectRadialBlurRenderer, Blur256ToBlur256Verts) == 0xb0);
FABLE_STATIC_ASSERT_AT(164, offsetof(CEngineScreenEffectRadialBlurRenderer, TextureToBackBufferVerts) == 0x110);
FABLE_STATIC_ASSERT_AT(165, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurCenter_X) == 0x170);
FABLE_STATIC_ASSERT_AT(166, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurCenter_Y) == 0x174);
FABLE_STATIC_ASSERT_AT(167, offsetof(CEngineScreenEffectRadialBlurRenderer, AreaCenter_X) == 0x178);
FABLE_STATIC_ASSERT_AT(168, offsetof(CEngineScreenEffectRadialBlurRenderer, AreaCenter_Y) == 0x17c);
FABLE_STATIC_ASSERT_AT(169, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurCenterWorldTrackPosition_X) == 0x180);
FABLE_STATIC_ASSERT_AT(170, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurCenterWorldTrackPosition_Y) == 0x184);
FABLE_STATIC_ASSERT_AT(171, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurCenterWorldTrackPosition_Z) == 0x188);
FABLE_STATIC_ASSERT_AT(172, offsetof(CEngineScreenEffectRadialBlurRenderer, AreaCenterWorldTrackPosition_X) == 0x18c);
FABLE_STATIC_ASSERT_AT(173, offsetof(CEngineScreenEffectRadialBlurRenderer, AreaCenterWorldTrackPosition_Y) == 0x190);
FABLE_STATIC_ASSERT_AT(174, offsetof(CEngineScreenEffectRadialBlurRenderer, AreaCenterWorldTrackPosition_Z) == 0x194);
FABLE_STATIC_ASSERT_AT(175, offsetof(CEngineScreenEffectRadialBlurRenderer, CurrentParameters_ThresholdR) == 0x198);
FABLE_STATIC_ASSERT_AT(176, offsetof(CEngineScreenEffectRadialBlurRenderer, CurrentParameters_ThresholdG) == 0x19c);
FABLE_STATIC_ASSERT_AT(177, offsetof(CEngineScreenEffectRadialBlurRenderer, CurrentParameters_ThresholdB) == 0x1a0);
FABLE_STATIC_ASSERT_AT(178, offsetof(CEngineScreenEffectRadialBlurRenderer, CurrentParameters_IntensityR) == 0x1a4);
FABLE_STATIC_ASSERT_AT(179, offsetof(CEngineScreenEffectRadialBlurRenderer, CurrentParameters_IntensityG) == 0x1a8);
FABLE_STATIC_ASSERT_AT(180, offsetof(CEngineScreenEffectRadialBlurRenderer, CurrentParameters_IntensityB) == 0x1ac);
FABLE_STATIC_ASSERT_AT(181, offsetof(CEngineScreenEffectRadialBlurRenderer, CurrentParameters_Length) == 0x1b0);
FABLE_STATIC_ASSERT_AT(182, offsetof(CEngineScreenEffectRadialBlurRenderer, CurrentParameters_Fade) == 0x1b4);
FABLE_STATIC_ASSERT_AT(183, offsetof(CEngineScreenEffectRadialBlurRenderer, CurrentParameters_Range) == 0x1b8);
FABLE_STATIC_ASSERT_AT(184, offsetof(CEngineScreenEffectRadialBlurRenderer, CurrentParameters_Twist) == 0x1bc);
FABLE_STATIC_ASSERT_AT(185, offsetof(CEngineScreenEffectRadialBlurRenderer, AreaTrack3DPos) == 0x1c0);
FABLE_STATIC_ASSERT_AT(186, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurTrack3DPos) == 0x1c1);
FABLE_STATIC_ASSERT_AT(187, offsetof(CEngineScreenEffectRadialBlurRenderer, ShowDebug) == 0x1c4);
FABLE_STATIC_ASSERT_AT(188, offsetof(CEngineScreenEffectRadialBlurRenderer, EffectSupported) == 0x1c8);
FABLE_STATIC_ASSERT_AT(189, offsetof(CEngineScreenEffectRadialBlurRenderer, UseEnvironmentParameters) == 0x1c9);
FABLE_STATIC_ASSERT_AT(190, offsetof(CEngineScreenEffectRadialBlurRenderer, BlurToBackBufferVerts) == 0x1cc);

#endif // FABLE_RETAIL_CENGINESCREENEFFECTRADIALBLURRENDERER
#endif // FABLE_ENGINE_CENGINESCREENEFFECTRADIALBLURRENDERER_H
