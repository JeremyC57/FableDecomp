#ifndef FABLE_ENGINE_CENGINELANDSCAPERENDERER_H
#define FABLE_ENGINE_CENGINELANDSCAPERENDERER_H
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER
// Retail opt-in (chunk 723): CEngineLandscapeRenderer : CEngineComponent (RTTI), vtable 0x012A2B54, sizeof 0x6B4 (operator new 0x6B4).
// Members: Ego_r.pdb names at the retail offsets, typed so that the destructor 0x00B67920 destroys them in retail's reverse order.
// Two corrections to the default model below, both from that destructor: GPUUpdateQueue is 4 bytes (+0x0C, no TaskList) and
// MeshBuilder starts at +0x10 (0x488 bytes; `lea ecx,[esi+10h] ; call ~CEngineLandscapeMeshBuilder 0x00BE2B20`). Nested structs:
// CLandscapeSettings (U, ?GetSettings@CEngineLandscapeRenderer@@QAEABUCLandscapeSettings@1@XZ), CSubPatchSorterEntry /
// CBackgroundLoadingOcclusionBoxTask (U, 8 bytes, Ego_r bitfields), CFastForegroundTextureLoadInfo (three CArrays, retail 0x24).
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#ifndef FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CINDEXBUFFER
#endif
#ifndef FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER
#endif
#ifndef FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE
#endif
#ifndef FABLE_RETAIL_CLANDSCAPEPATCHTESSELATOR
#define FABLE_RETAIL_CLANDSCAPEPATCHTESSELATOR
#endif
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CArray.h"
#include "engine/CEngineComponent.h"
#include "engine/CLandscapeGPUUpdateQueue.h"
#include "engine/CEngineLandscapeMeshBuilder.h"
#include "engine/CIndexBuffer.h"
#include "engine/CTexture.h"
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
#include "engine/CLandscapePatchTesselator.h"
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
#include "engine/C4DVector.h"
#endif
class CEngineLandscapeMemoryManager;
class CEngineMemoryInit;
class CLandscapeBackgroundPatch;
class CLandscapeBackgroundTreeNode;
enum EWaterType;                                                         // MS forward enum
struct CLandscapeTheme {                                                 // Ego_r.pdb, 0x38 bytes
    long       BaseTexture;                                              // +0x00
    long       BackgroundBaseTexture;                                    // +0x04
    long       CliffTexture;                                             // +0x08
    long       BackgroundCliffTexture;                                   // +0x0c
    long       BaseBumpMap;                                              // +0x10
    long       CliffBumpMap;                                             // +0x14
    long       BaseTextureMinMipMap;                                     // +0x18
    long       CliffTextureMinMipMap;                                    // +0x1c
    long       BaseBumpMapMinMipMap;                                     // +0x20
    long       CliffBumpMapMinMipMap;                                    // +0x24
    float      BaseSelfIllumination;                                     // +0x28
    float      CliffSelfIllumination;                                    // +0x2c
    EWaterType WaterType;                                                // +0x30
    float      WaterHeight;                                              // +0x34
#ifdef FABLE_RETAIL_CLANDSCAPETHEME_CTOR
    // Retail opt-in (FIX5, row 0x00B687D0 CEngineLandscapeRenderer::BuildThemes): FableWin.pdb ??0CLandscapeTheme@@QAE@XZ (0x02C922D0;
    // one PDB: FableWin only) zeroes the six texture ids, then WaterHeight (`fldz ; fstp [eax+34h]`), then WaterType, and leaves the
    // min mipmaps and self-illumination unset. Inline in retail: the resize(n) default element of BuildThemes stores exactly these
    // eight dwords (0x00B68814..0x00B68830). No layout change.
    CLandscapeTheme()
    {
        BaseTexture = 0;
        BackgroundBaseTexture = 0;
        CliffTexture = 0;
        BackgroundCliffTexture = 0;
        BaseBumpMap = 0;
        CliffBumpMap = 0;
        WaterHeight = 0.0f;
        WaterType = (EWaterType)0;
    }
#endif
};
class CEngineLandscapeRenderer : public CEngineComponent {
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_LOADFOREGROUND_PASS30
    // FableWin 0x02C887C0 and Ego_r 0x009A90E0: original private member.
    bool LoadForegroundTextures(bool loading_new_scene);
#endif
public:
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_ADDFRAMEFOREGROUNDTEXTURESUSED
    // Add-only opt-in (agent FIX4, row 0x00BF4130 CEngineLandscapePatch::LoadTextures): Ego_r.pdb / FableWin.pdb
    // ?AddFrameForegroundTexturesUsed@CEngineLandscapeRenderer@@QAEXPBGJM@Z, landed row 0x00B67EC0. Declaration only; no layout change.
    void AddFrameForegroundTexturesUsed(const unsigned short* textures, long count, float priority);   // 0x00B67EC0
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_LOADFOREGROUND_PASS30
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams&);  // FableWin 02C86C50, retail vtable slot 3.
#endif
    struct CLandscapeSettings {                                          // Ego_r.pdb, 0x4c bytes
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_CTOR
        // Retail opt-in (wfE7, row 0x00B69000): FableWin.pdb ??0CLandscapeSettings@CEngineLandscapeRenderer@@QAE@XZ (/Od 14 instructions:
        // prologue / epilogue + the two C4DVector member ctors = an empty body; no Ego_r.pdb or Fable.exe copy: inline, the renderer ctor
        // sets every field in its own body, 0x00B6926A..0x00B692F9).
        CLandscapeSettings() { }
#else
        CLandscapeSettings();                                            // ??0CLandscapeSettings@CEngineLandscapeRenderer@@QAE@XZ
#endif
        float         MeshDetailLevel;                                   // +0x00
        float         ProceduralTextureDetail;                           // +0x04
        bool          DrawForeground;                                    // +0x08
        bool          DrawBackground;                                    // +0x09
        bool          DrawBackgroundWater;                               // +0x0a
        float         ForegroundFadeStart;                               // +0x0c
        float         ForegroundFadeEnd;                                 // +0x10
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
        C4DVector     ForegroundFadeTransform;                           // +0x14
        C4DVector     BackgroundFadeTransform;                           // +0x24
#else
        unsigned char ForegroundFadeTransform[0x10];                     // +0x14 C4DVector
        unsigned char BackgroundFadeTransform[0x10];                     // +0x24 C4DVector
#endif
        bool          EnableUpdate;                                      // +0x34
        bool          FogEnable;                                         // +0x35
        bool          StaticMapOcclusionEnable;                          // +0x36
        bool          BumpMappingEnabled;                                // +0x37
        float         LODUpdateMaxTime;                                  // +0x38
        float         ForegroundMaxPixelsPerTexel;                       // +0x3c
        bool          EnableForegroundWithoutGameMap;                    // +0x40
        bool          DrawDebugDisplay;                                  // +0x41
        long          MinimumFileBlockSize;                              // +0x44
        bool          UpdateTesselation;                                 // +0x48
    };
    struct CSubPatchSorterEntry {                                        // Ego_r.pdb, 8 bytes
        CLandscapeBackgroundPatch* Patch;                                // +0x00
        long AddedThisFrame : 1;                                         // +0x04
        long IsOcclusionBox : 1;
        long OcclusionID : 30;
    };
    struct CBackgroundLoadingOcclusionBoxTask {                          // Ego_r.pdb, 8 bytes
        CLandscapeBackgroundTreeNode* Node;                              // +0x00
        long Visible : 1;                                                // +0x04
        long VisibilityFlagValid : 1;
        long OcclusionID : 30;
    };
    class CFastForegroundTextureLoadInfo {                               // Ego_r.pdb; retail 0x24 (three 12-byte CArrays)
    public:
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_CTOR
        // (same opt-in) FableWin.pdb ??0CFastForegroundTextureLoadInfo@CEngineLandscapeRenderer@@QAE@XZ, inline in retail (the three CArrays
        // zeroed in place, 0x00B69232..0x00B69262): the default member ctors only.
        CFastForegroundTextureLoadInfo() { }
#else
        CFastForegroundTextureLoadInfo();                                // ??0CFastForegroundTextureLoadInfo@CEngineLandscapeRenderer@@QAE@XZ
#endif
        CArray<unsigned long> TexturesUsedThisFrame;                     // +0x00
        CArray<float>         TextureIDToMinPatchDistanceSquared;        // +0x0c
        CArray<unsigned char> CurrentTextureLODLevels;                   // +0x18
    };
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_PASS22_LODBAND
    // FableWin original02DE53C0 and retail00BF7D57: no bounds check in release.
    float GetLODZBandZ(long band) { return LODZBandsZ[band]; }
#endif
    CEngineLandscapeRenderer(const CEngineMemoryInit& init);             // ??0CEngineLandscapeRenderer@@QAE@ABVCEngineMemoryInit@@@Z
    virtual ~CEngineLandscapeRenderer();                                 // ??1CEngineLandscapeRenderer@@UAE@XZ 0x00B67920
    virtual unsigned long PeekSceneFilterFlags() const;                  // ?PeekSceneFilterFlags@CEngineLandscapeRenderer@@UBEKXZ (chunk 731)
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_ONRELEASEDEFAULTPOOLRESOURCES
    // Opt-in (NF46 round 7, row 0x00B676A0): Ego_r.pdb ?OnReleaseDefaultPoolResources@CEngineLandscapeRenderer@@UAEXXZ (the CEngineComponent
    // override, public virtual; retail 0x00B676A0). Declaration only: an override, no new slot.
    virtual void OnReleaseDefaultPoolResources();                        // 0x00B676A0
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_VIRTUALS
    // HP10 opt-in (2026-11-29, RHP8-4 / RHP9-6; row 0x00B6CA20): the class's whole override list in retail order. Retail vftable
    // 0x012A2B54 has 13 slots, all CEngineComponent's (its list: engine/CEngineComponent.h, FABLE_RETAIL_CENGINECOMPONENT); this class
    // overrides slots 0 1 3 4 9 10 11 and inherits 2 5 6 7 8 12. Slot 0 (~, above) and slot 10 (PeekSceneFilterFlags, above) are
    // declared unconditionally; slot 3 and slot 11 already have opt-ins and are declared here only when those are off. Ego_r.pdb and
    // FableWin.pdb carry every name. Declarations only: an override takes its base's slot and adds none.
    virtual void FrameStart(const CEngineComponentParams&);              // slot 1  0x00B68610
#ifndef FABLE_RETAIL_CENGINELANDSCAPERENDERER_LOADFOREGROUND_PASS30
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams&);  // slot 3  0x00B684F0
#endif
    virtual void Render(const CEngineComponentRenderParams&);            // slot 4  0x00B6B0B0
    virtual CCharString GetConsoleEnableFunctionName();                  // slot 9  0x00B6CA20
#ifndef FABLE_RETAIL_CENGINELANDSCAPERENDERER_ONRELEASEDEFAULTPOOLRESOURCES
    virtual void OnReleaseDefaultPoolResources();                        // slot 11 0x00B676A0
#endif
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
    // Retail opt-in (chunk 2030, row 0x00BEA110 CEngineWaterSettings::UpdateConstants): Ego_r.pdb / FableWin.pdb
    // ?GetSettings@CEngineLandscapeRenderer@@QAEABUCLandscapeSettings@1@XZ, inline in retail (0x00BEA579 `fld [ecx+614h]` =
    // Settings.ForegroundFadeStart, 0x00BEA696 / 0x00BEA69F `fld [eax+62Ch]` / `[eax+638h]` = BackgroundFadeTransform X / W), with the two
    // fade transforms typed C4DVector (Ego_r.pdb CLandscapeSettings). Same size.
    const CLandscapeSettings& GetSettings() { return Settings; }
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_FOREGROUND_SHADERS
    // Add-only opt-in (agent FIX8, row 0x00BF4570 CEngineLandscapePatch::RenderForeground): the FableWin.pdb foreground accessors (one PDB each).
    // Inline in retail: ?GetForegroundPixelShader@CEngineLandscapeRenderer@@QAEAAVCPixelShader@@XZ (FableWin 0x02DFB1E0; retail 0x00BF500F
    // `add ecx,568h`), ?GetForegroundShadowedPixelShader@..@@QAEAAVCPixelShader@@XZ (0x02DFB200, `mov edx,[ecx+5A0h]`),
    // ?GetForegroundBumpShadowedPixelShader@..@@QAEAAVCPixelShader@@XZ (0x02DFB220, `[edx+5A4h]`), ?GetForegroundBlendTable@..@@QAEAAVCTexture@@J@Z
    // (0x02CE5FF0, `lea eax,[ecx+eax*8+5BCh]`) and ?GetForgroundTextureLODNeeded@..@@QAEJJ@Z (0x02DFAF80, the CArray<unsigned char> read at
    // +0x6A4, retail 0x00BF51DE). Out of line in retail (this module): the five vertex-shader pickers, declarations only.
    CPixelShader& GetForegroundPixelShader() { return ForegroundPixelShader; }
    CPixelShader& GetForegroundShadowedPixelShader() { return *ForegroundShadowedPixelShader; }
    CPixelShader& GetForegroundBumpShadowedPixelShader() { return *ForegroundBumpShadowedPixelShader; }
    CTexture& GetForegroundBlendTable(long direction) { return ForegroundBlendTables[direction]; }
    long GetForgroundTextureLODNeeded(long texture_index) { return FastForegroundTextureLoadInfo.CurrentTextureLODLevels[texture_index]; }
    CVertexShader& GetForegroundVertexShader(long light_count);                  // 0x00BF5C20
    CVertexShader& GetForegroundSpotLightVertexShader(long light_count);         // 0x00BF5C60
    CVertexShader& GetForegroundShadowedVertexShader(long light_count);          // 0x00BF5CA0
    CVertexShader& GetForegroundBumpShadowedVertexShader(long light_count);      // 0x00BF5CD0
    CVertexShader& GetForegroundSpotShadowedVertexShader(long light_count);      // 0x00BF5D00
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_CTOR
    // (same opt-in) Ego_r.pdb / FableWin.pdb ?CalcForegroundFadeFactors@CEngineLandscapeRenderer@@QAEXXZ (0x00B671E0, landed) and the private
    // ?BuildThemes@CEngineLandscapeRenderer@@AAEXXZ (0x00B687D0, landed), called by the ctor. Declarations only.
    void CalcForegroundFadeFactors();                                    // 0x00B671E0
private:
    void BuildThemes();                                                  // 0x00B687D0
public:
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_BLENDTABLES
    // Retail opt-in (chunk 1023, row 0x00B67270): Ego_r.pdb ?BuildBlendingTables@CEngineLandscapeRenderer@@AAEXXZ (private; the
    // five 128x128 ForegroundBlendTables). Declaration only.
private:
    void BuildBlendingTables();                                          // 0x00B67270
public:
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_ZSORT
    // Nested opt-in (chunk 1016, row 0x00B67E30): Ego_r.pdb / FableWin.pdb
    // ?RegisterSubPatchForZSorting@CEngineLandscapeRenderer@@QAEXAAJPAVCLandscapeBackgroundPatch@@@Z (out of line at 0x00B67E30; the
    // only caller 0x00BE5D20 passes the patch's slot word and the patch). A declaration only: no layout change.
    void RegisterSubPatchForZSorting(long& index, CLandscapeBackgroundPatch* patch);    // 0x00B67E30
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_UNREGISTERSUBPATCHFORZSORTING
    // Nested opt-in (NF265, row 0x00BE6090): Ego_r.pdb / FableWin.pdb ?UnregisterSubPatchForZSorting@CEngineLandscapeRenderer@@QAEXAAJ@Z
    // (retail 0x00B677A0; ~CLandscapeBackgroundPatch 0x00BE6090 passes its ZSorterHandle slot by reference). Declaration only: no layout change.
    void UnregisterSubPatchForZSorting(long& index);                     // 0x00B677A0
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_RENDERSORTED
    // Retail opt-in (row 0x00B68DA0): Ego_r.pdb / FableWin.pdb ?RenderSortedPatches@CEngineLandscapeRenderer@@AAEXXZ,
    // ?SetupCommonStates@CEngineLandscapeRenderer@@AAEXXZ, ?PostRenderClearRenderStates@CEngineLandscapeRenderer@@AAEXXZ (all private).
private:
    void SetupCommonStates();                                            // 0x00B67480
    void PostRenderClearRenderStates();                                  // 0x00B67510
    void RenderSortedPatches();                                          // 0x00B68DA0
public:
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_PEEKTHEME
    // Retail opt-in (row 0x00BEAB40 CWaterPatchMesh::GetWaterType): FableWin.pdb inline accessor
    // ?PeekTheme@CEngineLandscapeRenderer@@QBEABUCLandscapeTheme@@K@Z (expanded at 0x00BEAC00: `mov ecx,[renderer+4B8h] ; imul edx,38h`).
    const CLandscapeTheme& PeekTheme(unsigned long index) const { return LandscapeThemes[index]; }
#endif
    CLandscapeGPUUpdateQueue       GPUUpdateQueue;                       // +0x00c
    CEngineLandscapeMeshBuilder    MeshBuilder;                          // +0x010
    float                          LODZBandsZ[8];                        // +0x498
    CArray<CLandscapeTheme>        LandscapeThemes;                      // +0x4b8
    CVertexShader                  BackgroundVertexShader;               // +0x4c4
    CVertexShader                  BackgroundAlphaVertexShader;          // +0x4cc
    CVertexShader                  ForegroundBlackoutVertexShader;       // +0x4d4
    CArray<CVertexShader>          ForegroundVertexShaders;              // +0x4dc
    CArray<CVertexShader>          ForegroundSpotLightVertexShaders;     // +0x4e8
    CArray<CVertexShader>          ForegroundDepthBufferShadowedVertexShaders;      // +0x4f4
    CArray<CVertexShader>          ForegroundBumpDepthBufferShadowedVertexShaders;  // +0x500
    CArray<CVertexShader>          ForegroundSpotDepthBufferShadowedVertexShaders;  // +0x50c
    CVertexShader                  ProcTextureVertexShader;              // +0x518
    CArray<CVertexShader>          ForegroundColourBufferShadowedVertexShaders;     // +0x520
    CArray<CVertexShader>          ForegroundBumpColourBufferShadowedVertexShaders; // +0x52c
    CArray<CVertexShader>          ForegroundSpotColourBufferShadowedVertexShaders; // +0x538
    CArray<CVertexShader>*         ForegroundShadowedVertexShaders;      // +0x544
    CArray<CVertexShader>*         ForegroundBumpShadowedVertexShaders;  // +0x548
    CArray<CVertexShader>*         ForegroundSpotShadowedVertexShaders;  // +0x54c
    CVertexShader                  ShadowProjectionVertexShader;         // +0x550
    CVertexShader                  ShadowRenderVertexShader;             // +0x558
    CPixelShader                   BackgroundPixelShader;                // +0x560
    CPixelShader                   ForegroundPixelShader;                // +0x568
    CPixelShader                   ForegroundBlackoutPixelShader;        // +0x570
    CPixelShader                   ForegroundDepthBufferShadowedPixelShader;        // +0x578
    CPixelShader                   ForegroundBumpDepthBufferShadowedPixelShader;    // +0x580
    CPixelShader                   ForegroundColourBufferShadowedPixelShader;       // +0x588
    CPixelShader                   ForegroundBumpColourBufferShadowedPixelShader;   // +0x590
    CPixelShader                   ProcTexturePixelShader;               // +0x598
    CPixelShader*                  ForegroundShadowedPixelShader;        // +0x5a0
    CPixelShader*                  ForegroundBumpShadowedPixelShader;    // +0x5a4
    CIndexBuffer                   ForegroundBasePatchIndexBuffer;       // +0x5a8
    CTexture                       ForegroundBlendTables[5];             // +0x5bc
    CArray<CSubPatchSorterEntry>   SortedSubPatchList;                   // +0x5e4
    CArray<CBackgroundLoadingOcclusionBoxTask> BackgroundLoadingOcclusionTests;     // +0x5f0
    CArray<long>                   FreeBackgroundLoadingOcclusionHandles;           // +0x5fc
    CLandscapeSettings             Settings;                             // +0x608
    CArray<unsigned short>         TesselationOverflowIndexBuffer;       // +0x654
    CArray<CTVertexLandscapeBackground> TesselationOverflowVertexBuffer; // +0x660
    CLandscapePatchTesselator      Tesselator;                           // +0x66c
    CFastForegroundTextureLoadInfo FastForegroundTextureLoadInfo;        // +0x68c
#ifdef FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
    // Original public accessor to the private memory-manager member.
    CEngineLandscapeMemoryManager* GetMemoryManager() { return MemoryManager; }
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETMESHBUILDER
    // Add-only opt-in (agent FIX6, row 0x00BFE050 CLandscapeLayerMesh::LoadForeground): FableWin.pdb (one PDB)
    // ?GetMeshBuilder@CEngineLandscapeRenderer@@QAEAAVCEngineLandscapeMeshBuilder@@XZ (0x02CE0210), inline in retail. No layout change.
    CEngineLandscapeMeshBuilder& GetMeshBuilder() { return MeshBuilder; }
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_BACKGROUND_SHADERS
    // Add-only opt-in (agent FIX7, row 0x00BE6F70 CLandscapeBackgroundPatch::Render): FableWin.pdb (one PDB)
    // ?GetBackgroundVertexShader@CEngineLandscapeRenderer@@QAEAAVCVertexShader@@XZ (0x02CDE170),
    // ?GetBackgroundAlphaVertexShader@..@@QAEAAVCVertexShader@@XZ (0x02CDE190) and ?GetBackgroundPixelShader@..@@QAEAAVCPixelShader@@XZ (0x02CDE1B0), member accessors, inline in retail
    // (0x00BE71D3 `add ecx,560h`, 0x00BE74B6 `add ecx,4CCh`). No layout change.
    CVertexShader& GetBackgroundVertexShader() { return BackgroundVertexShader; }
    CVertexShader& GetBackgroundAlphaVertexShader() { return BackgroundAlphaVertexShader; }
    CPixelShader& GetBackgroundPixelShader() { return BackgroundPixelShader; }
#endif
    CEngineLandscapeMemoryManager* MemoryManager;                        // +0x6b0
};
FABLE_STATIC_ASSERT_AT(188, sizeof(CEngineLandscapeRenderer) == 0x6b4);
FABLE_STATIC_ASSERT_AT(189, offsetof(CEngineLandscapeRenderer, MeshBuilder) == 0x10);
FABLE_STATIC_ASSERT_AT(190, offsetof(CEngineLandscapeRenderer, LODZBandsZ) == 0x498);
FABLE_STATIC_ASSERT_AT(191, offsetof(CEngineLandscapeRenderer, BackgroundVertexShader) == 0x4c4);
FABLE_STATIC_ASSERT_AT(192, offsetof(CEngineLandscapeRenderer, ForegroundShadowedVertexShaders) == 0x544);
FABLE_STATIC_ASSERT_AT(193, offsetof(CEngineLandscapeRenderer, ForegroundBasePatchIndexBuffer) == 0x5a8);
FABLE_STATIC_ASSERT_AT(194, offsetof(CEngineLandscapeRenderer, ForegroundBlendTables) == 0x5bc);
FABLE_STATIC_ASSERT_AT(195, offsetof(CEngineLandscapeRenderer, Settings) == 0x608);
FABLE_STATIC_ASSERT_AT(196, offsetof(CEngineLandscapeRenderer, Tesselator) == 0x66c);
FABLE_STATIC_ASSERT_AT(197, offsetof(CEngineLandscapeRenderer, FastForegroundTextureLoadInfo) == 0x68c);
FABLE_STATIC_ASSERT_AT(198, offsetof(CEngineLandscapeRenderer, MemoryManager) == 0x6b0);
#else // flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CEngineLandscapeRenderer = 0xf5c.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CEngineLandscapeRenderer = 0x6b4.
// TLC drift (stl_layout.RESIZE): MeshBuilder is 0x484 bytes, not the STLport-relaid 0xcc0 -- operator new 0x6B4 and the landed
//   models of 0x00B677A0/0x00BF5CA0/0x00B6B0B0/0x00B68610/0x00BE5D80 put every later member 0x83C lower.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CEngineLandscapeMemoryManager;
class CPixelShader;

#pragma pack(push, 1)
class CEngineLandscapeRenderer {
public:
    void*                          __vftable;                // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char                  _pad_0x04[0x4];           // +0x04
    unsigned char                  _pad_0x08[0x4];           // +0x08
    unsigned char                  GPUUpdateQueue[0x8];      // +0x0c CLandscapeGPUUpdateQueue
    unsigned char                  MeshBuilder[0x484];       // +0x14 CEngineLandscapeMeshBuilder
    float                          LODZBandsZ[8];            // +0x498
    unsigned char                  LandscapeThemes[0xc];     // +0x4b8 CArray<CLandscapeTheme>
    unsigned char                  BackgroundVertexShader[0x8]; // +0x4c4 CVertexShader
    unsigned char                  BackgroundAlphaVertexShader[0x8]; // +0x4cc CVertexShader
    unsigned char                  ForegroundBlackoutVertexShader[0x8]; // +0x4d4 CVertexShader
    unsigned char                  ForegroundVertexShaders[0xc];  // +0x4dc CArray<CVertexShader>
    unsigned char                  ForegroundSpotLightVertexShaders[0xc];  // +0x4e8 CArray<CVertexShader>
    unsigned char                  ForegroundDepthBufferShadowedVertexShaders[0xc];  // +0x4f4 CArray<CVertexShader>
    unsigned char                  ForegroundBumpDepthBufferShadowedVertexShaders[0xc];  // +0x500 CArray<CVertexShader>
    unsigned char                  ForegroundSpotDepthBufferShadowedVertexShaders[0xc];  // +0x50c CArray<CVertexShader>
    unsigned char                  ProcTextureVertexShader[0x8]; // +0x518 CVertexShader
    unsigned char                  ForegroundColourBufferShadowedVertexShaders[0xc];  // +0x520 CArray<CVertexShader>
    unsigned char                  ForegroundBumpColourBufferShadowedVertexShaders[0xc];  // +0x52c CArray<CVertexShader>
    unsigned char                  ForegroundSpotColourBufferShadowedVertexShaders[0xc];  // +0x538 CArray<CVertexShader>
    void*                          ForegroundShadowedVertexShaders; // +0x544 CArray<CVertexShader> *
    void*                          ForegroundBumpShadowedVertexShaders; // +0x548 CArray<CVertexShader> *
    void*                          ForegroundSpotShadowedVertexShaders; // +0x54c CArray<CVertexShader> *
    unsigned char                  ShadowProjectionVertexShader[0x8]; // +0x550 CVertexShader
    unsigned char                  ShadowRenderVertexShader[0x8]; // +0x558 CVertexShader
    unsigned char                  BackgroundPixelShader[0x8]; // +0x560 CPixelShader
    unsigned char                  ForegroundPixelShader[0x8]; // +0x568 CPixelShader
    unsigned char                  ForegroundBlackoutPixelShader[0x8]; // +0x570 CPixelShader
    unsigned char                  ForegroundDepthBufferShadowedPixelShader[0x8]; // +0x578 CPixelShader
    unsigned char                  ForegroundBumpDepthBufferShadowedPixelShader[0x8]; // +0x580 CPixelShader
    unsigned char                  ForegroundColourBufferShadowedPixelShader[0x8]; // +0x588 CPixelShader
    unsigned char                  ForegroundBumpColourBufferShadowedPixelShader[0x8]; // +0x590 CPixelShader
    unsigned char                  ProcTexturePixelShader[0x8]; // +0x598 CPixelShader
    CPixelShader*                  ForegroundShadowedPixelShader; // +0x5a0
    CPixelShader*                  ForegroundBumpShadowedPixelShader; // +0x5a4
    unsigned char                  ForegroundBasePatchIndexBuffer[0x14]; // +0x5a8 CIndexBuffer
    unsigned char                  ForegroundBlendTables[0x28]; // +0x5bc CTexture[5]
    unsigned char                  SortedSubPatchList[0xc];  // +0x5e4 CArray<CEngineLandscapeRenderer::CSubPatchSorterEntry>
    unsigned char                  BackgroundLoadingOcclusionTests[0xc];  // +0x5f0 CArray<CEngineLandscapeRenderer::CBackgroundLoadingOcclusionBoxTask>
    unsigned char                  FreeBackgroundLoadingOcclusionHandles[0xc];  // +0x5fc CArray<long>
    unsigned char                  Settings[0x4c];           // +0x608 CLandscapeSettings
    unsigned char                  TesselationOverflowIndexBuffer[0xc];  // +0x654 CArray<unsigned_short>
    unsigned char                  TesselationOverflowVertexBuffer[0xc];  // +0x660 CArray<CTVertexLandscapeBackground>
    unsigned char                  Tesselator[0x20];         // +0x66c CLandscapePatchTesselator
    unsigned char                  FastForegroundTextureLoadInfo[0x24]; // +0x68c CFastForegroundTextureLoadInfo
    CEngineLandscapeMemoryManager* MemoryManager;            // +0x6b0
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(265, sizeof(CEngineLandscapeRenderer) == 0x6b4);
FABLE_STATIC_ASSERT_AT(266, offsetof(CEngineLandscapeRenderer, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(267, offsetof(CEngineLandscapeRenderer, GPUUpdateQueue) == 0xc);
FABLE_STATIC_ASSERT_AT(268, offsetof(CEngineLandscapeRenderer, MeshBuilder) == 0x14);
FABLE_STATIC_ASSERT_AT(269, offsetof(CEngineLandscapeRenderer, LODZBandsZ) == 0x498);
FABLE_STATIC_ASSERT_AT(270, offsetof(CEngineLandscapeRenderer, LandscapeThemes) == 0x4b8);
FABLE_STATIC_ASSERT_AT(271, offsetof(CEngineLandscapeRenderer, BackgroundVertexShader) == 0x4c4);
FABLE_STATIC_ASSERT_AT(272, offsetof(CEngineLandscapeRenderer, BackgroundAlphaVertexShader) == 0x4cc);
FABLE_STATIC_ASSERT_AT(273, offsetof(CEngineLandscapeRenderer, ForegroundBlackoutVertexShader) == 0x4d4);
FABLE_STATIC_ASSERT_AT(274, offsetof(CEngineLandscapeRenderer, ForegroundVertexShaders) == 0x4dc);
FABLE_STATIC_ASSERT_AT(275, offsetof(CEngineLandscapeRenderer, ForegroundSpotLightVertexShaders) == 0x4e8);
FABLE_STATIC_ASSERT_AT(276, offsetof(CEngineLandscapeRenderer, ForegroundDepthBufferShadowedVertexShaders) == 0x4f4);
FABLE_STATIC_ASSERT_AT(277, offsetof(CEngineLandscapeRenderer, ForegroundBumpDepthBufferShadowedVertexShaders) == 0x500);
FABLE_STATIC_ASSERT_AT(278, offsetof(CEngineLandscapeRenderer, ForegroundSpotDepthBufferShadowedVertexShaders) == 0x50c);
FABLE_STATIC_ASSERT_AT(279, offsetof(CEngineLandscapeRenderer, ProcTextureVertexShader) == 0x518);
FABLE_STATIC_ASSERT_AT(280, offsetof(CEngineLandscapeRenderer, ForegroundColourBufferShadowedVertexShaders) == 0x520);
FABLE_STATIC_ASSERT_AT(281, offsetof(CEngineLandscapeRenderer, ForegroundBumpColourBufferShadowedVertexShaders) == 0x52c);
FABLE_STATIC_ASSERT_AT(282, offsetof(CEngineLandscapeRenderer, ForegroundSpotColourBufferShadowedVertexShaders) == 0x538);
FABLE_STATIC_ASSERT_AT(283, offsetof(CEngineLandscapeRenderer, ForegroundShadowedVertexShaders) == 0x544);
FABLE_STATIC_ASSERT_AT(284, offsetof(CEngineLandscapeRenderer, ForegroundBumpShadowedVertexShaders) == 0x548);
FABLE_STATIC_ASSERT_AT(285, offsetof(CEngineLandscapeRenderer, ForegroundSpotShadowedVertexShaders) == 0x54c);
FABLE_STATIC_ASSERT_AT(286, offsetof(CEngineLandscapeRenderer, ShadowProjectionVertexShader) == 0x550);
FABLE_STATIC_ASSERT_AT(287, offsetof(CEngineLandscapeRenderer, ShadowRenderVertexShader) == 0x558);
FABLE_STATIC_ASSERT_AT(288, offsetof(CEngineLandscapeRenderer, BackgroundPixelShader) == 0x560);
FABLE_STATIC_ASSERT_AT(289, offsetof(CEngineLandscapeRenderer, ForegroundPixelShader) == 0x568);
FABLE_STATIC_ASSERT_AT(290, offsetof(CEngineLandscapeRenderer, ForegroundBlackoutPixelShader) == 0x570);
FABLE_STATIC_ASSERT_AT(291, offsetof(CEngineLandscapeRenderer, ForegroundDepthBufferShadowedPixelShader) == 0x578);
FABLE_STATIC_ASSERT_AT(292, offsetof(CEngineLandscapeRenderer, ForegroundBumpDepthBufferShadowedPixelShader) == 0x580);
FABLE_STATIC_ASSERT_AT(293, offsetof(CEngineLandscapeRenderer, ForegroundColourBufferShadowedPixelShader) == 0x588);
FABLE_STATIC_ASSERT_AT(294, offsetof(CEngineLandscapeRenderer, ForegroundBumpColourBufferShadowedPixelShader) == 0x590);
FABLE_STATIC_ASSERT_AT(295, offsetof(CEngineLandscapeRenderer, ProcTexturePixelShader) == 0x598);
FABLE_STATIC_ASSERT_AT(296, offsetof(CEngineLandscapeRenderer, ForegroundShadowedPixelShader) == 0x5a0);
FABLE_STATIC_ASSERT_AT(297, offsetof(CEngineLandscapeRenderer, ForegroundBumpShadowedPixelShader) == 0x5a4);
FABLE_STATIC_ASSERT_AT(298, offsetof(CEngineLandscapeRenderer, ForegroundBasePatchIndexBuffer) == 0x5a8);
FABLE_STATIC_ASSERT_AT(299, offsetof(CEngineLandscapeRenderer, ForegroundBlendTables) == 0x5bc);
FABLE_STATIC_ASSERT_AT(300, offsetof(CEngineLandscapeRenderer, SortedSubPatchList) == 0x5e4);
FABLE_STATIC_ASSERT_AT(301, offsetof(CEngineLandscapeRenderer, BackgroundLoadingOcclusionTests) == 0x5f0);
FABLE_STATIC_ASSERT_AT(302, offsetof(CEngineLandscapeRenderer, FreeBackgroundLoadingOcclusionHandles) == 0x5fc);
FABLE_STATIC_ASSERT_AT(303, offsetof(CEngineLandscapeRenderer, Settings) == 0x608);
FABLE_STATIC_ASSERT_AT(304, offsetof(CEngineLandscapeRenderer, TesselationOverflowIndexBuffer) == 0x654);
FABLE_STATIC_ASSERT_AT(305, offsetof(CEngineLandscapeRenderer, TesselationOverflowVertexBuffer) == 0x660);
FABLE_STATIC_ASSERT_AT(306, offsetof(CEngineLandscapeRenderer, Tesselator) == 0x66c);
FABLE_STATIC_ASSERT_AT(307, offsetof(CEngineLandscapeRenderer, FastForegroundTextureLoadInfo) == 0x68c);
FABLE_STATIC_ASSERT_AT(308, offsetof(CEngineLandscapeRenderer, MemoryManager) == 0x6b0);
#endif // FABLE_RETAIL_CENGINELANDSCAPERENDERER

#ifdef FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
// NEngineInternal::GPLandscapeRenderer, the engine's landscape renderer instance, at 0x01436EA8 (add-only opt-in, NF260).
// Spelling: ?GPLandscapeRenderer@NEngineInternal@@3PAVCEngineLandscapeRenderer@@A (Ego_r.pdb / FableWin.pdb / Ego_d.pdb).
// Address: both PDBs' S_GDATA32 records put it at GPResourceManager + 0x10, after GPLightingManager / GPCamera / GPEngine,
// and the table binds those four at 0x01436E98 / 9C / A0 / A4 (nf256 proof). Declared for either layout branch above.
namespace NEngineInternal { extern CEngineLandscapeRenderer* GPLandscapeRenderer; }
#endif

#endif // FABLE_ENGINE_CENGINELANDSCAPERENDERER_H
