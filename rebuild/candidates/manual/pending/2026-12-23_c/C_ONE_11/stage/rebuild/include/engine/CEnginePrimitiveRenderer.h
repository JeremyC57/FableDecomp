#ifndef FABLE_ENGINE_CENGINEPRIMITIVERENDERER_H
#define FABLE_ENGINE_CENGINEPRIMITIVERENDERER_H
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
// Opt-in (LF3 link-first, 2026-12-19, rows 0x00B31FE0 / 0x00B32000 and their callers 0x00BF9CC0 / 0x00BFA8A0): the two primitive
// descriptions of the Ego_r.pdb / FableWin.pdb update members, in their PDB namespaces (forward declarations only; both branches below).
class CEnginePrimitiveHandle;
namespace NEnginePrimitiveManagerRepeatedStaticMeshes { struct CAddMeshDesc; }
namespace NEnginePrimitiveManagerRepeatedZSprites { struct CAddPrimitiveDesc; }
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER
// Retail branch (chunk 731, 2026-11-03): RTTI .?AVCEnginePrimitiveRenderer@@ (vtable 0x012A1348) : CEnginePrimitiveRendererSharedData (+0x0), CEngineComponent (+0x268); sizeof 0x350 from
// CEngine::Initialise 0x00B26360 (`new` of 0x350 bytes before the constructor call). Constructor ??0CEnginePrimitiveRenderer@@QAE@XZ 0x00B33B50 and
// the PeekSceneFilterFlags override (?PeekSceneFilterFlags@CEnginePrimitiveRenderer@@UBEKXZ): Ego_r.pdb / FableWin.pdb. Own members are
// not modelled yet (one opaque block; the generated Ego_r model below lists their names).
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#include "rebuild_abi.h"
#include "engine/CEnginePrimitiveRendererSharedData.h"
#include "engine/CEngineComponent.h"
#ifdef FABLE_RETAIL_PRIMITIVE_STAT_NAMES
#include "engine/EEnginePrimitiveStatIndex.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"
class CCharString;
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SCENELIST
#include "engine/CArray.h"
class CEngineScene;
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
// Retail opt-in (wfE7, row 0x00B33B50 CEnginePrimitiveRenderer::CEnginePrimitiveRenderer): the own members typed with their Ego_r.pdb
// names / types in Ego_r order at the retail offsets (STLport 12-byte CArray; the ctor zeroes +0x274..+0x340 in this order, the landed
// dtor 0x00B33520 releases them in reverse) and the private ?AddPrimitiveManager@CEnginePrimitiveRenderer@@AAEXABV?$CCountedPointer@VCEnginePrimitiveManager@@@@@Z
// (0x00B33AE0, landed). Takes precedence over _SCENELIST / _STATICMESHMANAGER (same offsets).
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
class CEngineScene;
class CEnginePrimitiveManager;
class CEnginePrimitiveManagerStaticMeshes;
class CEnginePrimitiveManagerAnimatedMeshes;
class CEnginePrimitiveManagerRepeatedStaticMeshes;
class CEnginePrimitiveManagerRepeatedZSprites;
class CEnginePrimitiveManagerSprites;
class CEnginePrimitiveManagerFlareSprites;
class CEnginePrimitiveManagerWeaponTrails;
class CEnginePrimitiveManagerSpriteTrails;
class CEnginePrimitiveManagerLines;
class CEnginePrimitiveManagerText;
class CEnginePrimitiveManagerGameMeshes;
class CEnginePrimitiveOcclusionGroupManager;
class CEnginePrimitiveGroupManager;
class CEnginePrimitiveChangerManager;
class CEngineClothRenderer;
class CEnginePrimitiveManagerParticleLineGroup;
class CEnginePrimitiveManagerParticleMeshGroup;
class CEnginePrimitiveManagerParticleSpriteGroup;
class CEnginePrimitiveManagerParticleSpriteTrailGroup;
class CEnginePrimitiveManagerParticleGroup;
class CEnginePrimitiveManagerDecal;
class CEnginePrimitiveManagerParticleDecalGroup;
class CEnginePrimitiveManagerWeatherMask;
#endif
class CEngineInit;
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_PRERENDERLAYER
#include "engine/CEnginePrimitiveEnums.h"
#endif
#ifdef FABLE_RETAIL_PASS22_ANIMATED_MESH_RENDER
class C3DMeshInfo;
#endif
#ifdef FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
// Original Ego_r/FableWin TPI and module916 call sites; private evidence in00ba115c.
class CEngineClothRenderer;
#endif

#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_STATICMESHMANAGER
#include "engine/CCountedPointer.h"
#include "engine/CEnginePrimitiveManagerStaticMeshes.h"
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_PASS22_DRAWDISTANCE
#include "engine/EEngineVideoOptionQuality.h"
#include "engine/CEngineVideoOptionsDef.h"
#include "engine/CEngineScene.h"
#include "engine/CCountedPointer.h"
#include "engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h"
#include "engine/CArray.h"
#endif
class CEnginePrimitiveRenderer : public CEnginePrimitiveRendererSharedData, public CEngineComponent {
public:
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVERENDERER
    // Opt-in: the functions that the class overrides in the table of CEngineComponent (0x012A1348), as Ego_r.pdb and FableWin.pdb declare them.
    virtual void FrameStart(const CEngineComponentParams& params);        // slot 1, 0x00B32660
    virtual void FrameEnd(const CEngineComponentParams& params);          // slot 2, 0x00B32820
#ifndef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_LOADNEWSCENE
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams& params);   // slot 3, 0x00B328C0
#endif
#ifndef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_RENDER
    virtual void Render(const CEngineComponentRenderParams& params);      // slot 4, 0x00B33010
#endif
    virtual CCharString GetConsoleEnableFunctionName();                   // slot 9, 0x00B38C90
    virtual ~CEnginePrimitiveRenderer();                                  // 0x00B33520, which the deleting destructor 0x00B38D10 calls
#endif
#ifdef FABLE_RETAIL_PRIMITIVE_STAT_NAMES
    void ProcessPrimitiveStats(const std::map<unsigned long, unsigned long>&, EEnginePrimitiveStatIndex, unsigned long&, CArray<CCharString>&) const;
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_LOADNEWSCENE
    // hand3c opt-in (row 0x00B328C0): Ego_r.pdb / FableWin.pdb ?LoadNewScene@CEnginePrimitiveRenderer@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z
    // (FableWin 0x02DA8F90), the CEngineComponent override (`this` is the +0x268 component, so the shared data reads at negative offsets).
    // Declaration only: no layout change.
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams& params);   // 0x00B328C0
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
    // Opt-in (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb publics
    // ?UpdateRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z
    // and ?UpdateRepeatedZSprite@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z
    // (forwarders to the repeated-mesh / repeated-z-sprite managers). Declarations only: no layout change.
    void UpdateRepeatedStaticMesh(const CEnginePrimitiveHandle& handle,
                                  const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc& desc);      // 0x00B31FE0
    void UpdateRepeatedZSprite(const CEnginePrimitiveHandle& handle,
                               const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc);        // 0x00B32000
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDREPEATED
    // Opt-in (rows 0x00B32F70, 0x00B32FF0; needs the forward declarations of _UPDATEREPEATED): Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change.
    CEnginePrimitiveHandle AddRepeatedStaticMesh(const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc& desc);       // 0x00B32F70
    CEnginePrimitiveHandle AddRepeatedZSprite(const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc);         // 0x00B32FF0
#endif
#ifdef FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
    void UpdateStaticMeshAlpha(const class CEnginePrimitiveHandle&, long);
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDSTATICMESH
    // Opt-in (wf1 row 0x00BFA920): Ego_r.pdb / FableWin.pdb
    // ?AddStaticMesh@CEnginePrimitiveRenderer@@QAE?AVCEnginePrimitiveHandle@@PBVC3DMeshInfo@@0ABVCMatrix3x4@@MABVCEngineFadeDistance@@JABVCRGBColour@@JM_NK@Z
    // 0x00B32F20 (declaration only; no layout change).
    class CEnginePrimitiveHandle AddStaticMesh(const class C3DMeshInfo*, const class C3DMeshInfo*, const class CMatrix3x4&, float,
                                               const class CEngineFadeDistance&, long, const class CRGBColour&, long, float, bool,
                                               unsigned long);
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDPRIMITIVE
    // NF150 opt-in (row 0x00B32E90): Ego_r.pdb / FableWin.pdb ?AddPrimitive@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitive@@@Z, the
    // tail-jump target of CEngine::AddPrimitive 0x00B23BB0 (`ret 4`). Declaration only; no layout change.
    void AddPrimitive(const class CEnginePrimitive& primitive);                                                  // 0x00B32E90
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SETPERSISTENTPRIMITIVE
    // NF150 opt-in (row 0x00B32E90, its callee): Ego_r.pdb / FableWin.pdb
    // ?SetPersistentPrimitive@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@ABVCEnginePrimitive@@K_N@Z (landed 0x00B324A0, `ret 10h`).
    // Declaration only.
    void SetPersistentPrimitive(class CEnginePrimitiveHandle& handle, const class CEnginePrimitive& primitive, unsigned long flags,
                                bool nonPersistent);                                                             // 0x00B324A0
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SETPRIMITIVEANIMATION
    // NF150 opt-in (row 0x00B31E90): Ego_r.pdb / FableWin.pdb
    // ?SetPrimitiveAnimation@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@ABVCEnginePrimitiveAnimation@@@Z (target of
    // CEngine::SetPrimitiveAnimation 0x00B23BE0, `ret 8`). Declaration only.
    void SetPrimitiveAnimation(class CEnginePrimitiveHandle& handle, const class CEnginePrimitiveAnimation& animation);   // 0x00B31E90
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SETPRIMITIVEPOSITION
    // NF150 opt-in (row 0x00B31EC0): Ego_r.pdb / FableWin.pdb
    // ?SetPrimitivePosition@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@ABVCEnginePrimitivePosition@@@Z (target of
    // CEngine::SetPrimitivePosition 0x00B23BF0, `ret 8`). Declaration only.
    void SetPrimitivePosition(class CEnginePrimitiveHandle& handle, const class CEnginePrimitivePosition& position);   // 0x00B31EC0
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDCHILDPRIMITIVE
    // NF150 opt-in (row 0x00B31EF0): Ego_r.pdb / FableWin.pdb
    // ?AddChildPrimitive@CEnginePrimitiveRenderer@@QAEKAAVCEnginePrimitiveHandle@@ABVCEnginePrimitive@@K@Z (target of
    // CEngine::AddChildPrimitive 0x00B23C20, `ret 0Ch`). Declaration only.
    unsigned long AddChildPrimitive(class CEnginePrimitiveHandle& handle, const class CEnginePrimitive& primitive,
                                    unsigned long flags);                                                        // 0x00B31EF0
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SETCHILDPRIMITIVE
    // NF150 opt-in (rows 0x00B31F20 / 0x00B31F70): Ego_r.pdb / FableWin.pdb, both overloads
    // ?SetChildPrimitive@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@K0ABVCEnginePrimitive@@K@Z (five arguments, `ret 14h`,
    // target of CEngine::SetChildPrimitive 0x00B23C30) and ?SetChildPrimitive@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@KABVCEnginePrimitive@@K@Z
    // (four arguments, `ret 10h`, target of 0x00B23C50). Declarations only.
    void SetChildPrimitive(class CEnginePrimitiveHandle& handle, unsigned long id, class CEnginePrimitiveHandle& childHandle,
                           const class CEnginePrimitive& primitive, unsigned long flags);                        // 0x00B31F20
    void SetChildPrimitive(class CEnginePrimitiveHandle& handle, unsigned long id, const class CEnginePrimitive& primitive,
                           unsigned long flags);                                                                 // 0x00B31F70
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_GETCHILDPRIMITIVEHANDLE
    // NF150 opt-in (row 0x00B31F50): Ego_r.pdb / FableWin.pdb
    // ?GetChildPrimitiveHandle@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@K0@Z (target of CEngine::GetChildPrimitiveHandle
    // 0x00B23C40, `ret 0Ch`). Declaration only.
    void GetChildPrimitiveHandle(class CEnginePrimitiveHandle& handle, unsigned long id, class CEnginePrimitiveHandle& childHandle);   // 0x00B31F50
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_CLEARCHILDPRIMITIVE
    // NF150 opt-in (row 0x00B31FA0): Ego_r.pdb / FableWin.pdb ?ClearChildPrimitive@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@K@Z
    // (target of CEngine::ClearChildPrimitive 0x00B23C60, `ret 8`). Declaration only.
    void ClearChildPrimitive(class CEnginePrimitiveHandle& handle, unsigned long id);                          // 0x00B31FA0
#endif
#ifdef FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
    bool GetBlockOnLoad() const {return BlockOnLoad;}
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_PASS22_DRAWDISTANCE
    // Retail opt-in (Codex pass22): Ego_r009D2DF0/FableWin02DA7E60, native00B32010.
    void SetDrawDistanceQuality(EEngineVideoOptionQuality, const CEngineVideoOptionsDef&);
#endif

#ifdef FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
// Original Ego_r/FableWin TPI and module916 call sites; private evidence in00ba115c.
 CEngineClothRenderer& GetClothRenderer()const {return *ClothRenderer;}
#endif

#ifdef FABLE_RETAIL_ANIMATED_MESH_WORLD_BOUNDS_PASS32
 // FableWin 02E78480 reads Radius directly and obtains the center by value.
 float GetBoundingRadiusAnimated(const C3DMeshInfo& mesh_info, float scale) const {
     return (mesh_info.GetBoundingSphere().Radius
             + mesh_info.GetBoundingSphere().GetCenter().GetMagnitude()) * scale + BoundingRadiusFix;
 }
#elif defined(FABLE_RETAIL_PASS22_ANIMATED_MESH_RENDER)
// Original two PDBs, donor02E82300 and native00BD71B0; evidence in00bd71cc.
 float GetBoundingRadiusAnimated(const C3DMeshInfo&,float)const;
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_PRERENDERLAYER
    // NF68 opt-in (row 0x00B32AD0): Ego_r.pdb 0x009D35F0 / FableWin.pdb 0x02DA92D0 ?PreRenderLayer@CEnginePrimitiveRenderer@@QAEXW4EEngineRenderLayer@@@Z
    // and the private ?InitialiseGlobalLights@CEnginePrimitiveRenderer@@AAEXXZ (Ego_r 0x009D32D0; retail 0x00B32300, landed). Declarations only.
    void PreRenderLayer(EEngineRenderLayer layer);                       // 0x00B32AD0
private:
    void InitialiseGlobalLights();                                       // 0x00B32300
public:
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_POSTRENDERLAYER_ONE
    // Opt-in (rows 0x00B32100, 0x00B32230): Ego_r.pdb and FableWin.pdb ?PostRenderLayer@CEnginePrimitiveRenderer@@QAEXXZ and the private
    // ?ResetWorldTransform@CEnginePrimitiveRenderer@@AAEXXZ. Declarations only.
    void PostRenderLayer();                                              // 0x00B32230
private:
    void ResetWorldTransform();                                          // 0x00B32100
public:
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_RENDER
    // WH3A opt-in (F-WH1D-1, row 0x00B33010): the CEngineComponent override ?Render@CEnginePrimitiveRenderer@@UAEXABVCEngineComponentRenderParams@@@Z
    // (Ego_r.pdb 0x009D3980 / FableWin.pdb 0x02DA80D0; `this` arrives as the +0x268 component) and the two layer helpers it calls,
    // ?RenderNonsortedPrimitives@CEnginePrimitiveRenderer@@QAEXXZ (Ego_r 0x009D2A60 / FableWin 0x02DA8050; retail 0x00B32610) and
    // ?PostRenderLayer@CEnginePrimitiveRenderer@@QAEXXZ (Ego_r 0x009D31A0 / FableWin 0x02DA94A0; retail 0x00B32230). Declarations only:
    // no layout change.
    virtual void Render(const CEngineComponentRenderParams& params);    // 0x00B33010
    void RenderNonsortedPrimitives();                                    // 0x00B32610
    void PostRenderLayer();                                              // 0x00B32230
#endif
    CEnginePrimitiveRenderer();                // 0x00B33B50 ??0CEnginePrimitiveRenderer@@QAE@XZ
    virtual unsigned long PeekSceneFilterFlags() const;
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
private:
    void AddPrimitiveManager(const CCountedPointer<CEnginePrimitiveManager>& manager);   // 0x00B33AE0
public:
    CArray<CCountedPointer<CEnginePrimitiveManager> > PrimitiveManagers;   // +0x274
    CCountedPointer<CEnginePrimitiveManagerStaticMeshes> StaticMeshManager; // +0x280
    CCountedPointer<CEnginePrimitiveManagerAnimatedMeshes> AnimatedMeshManager; // +0x288
    CCountedPointer<CEnginePrimitiveManagerRepeatedStaticMeshes> RepeatedStaticMeshManager; // +0x290
    CCountedPointer<CEnginePrimitiveManagerRepeatedZSprites> RepeatedZSpriteManager; // +0x298
    CCountedPointer<CEnginePrimitiveManagerSprites> SpriteManager; // +0x2a0
    CCountedPointer<CEnginePrimitiveManagerFlareSprites> FlareSpriteManager; // +0x2a8
    CCountedPointer<CEnginePrimitiveManagerWeaponTrails> WeaponTrailManager; // +0x2b0
    CCountedPointer<CEnginePrimitiveManagerSpriteTrails> SpriteTrailManager; // +0x2b8
    CCountedPointer<CEnginePrimitiveManagerLines> LineManager; // +0x2c0
    CCountedPointer<CEnginePrimitiveManagerText> TextManager;  // +0x2c8
    CCountedPointer<CEnginePrimitiveManagerGameMeshes> GameMeshManager; // +0x2d0
    CCountedPointer<CEnginePrimitiveOcclusionGroupManager> OcclusionGroupManager; // +0x2d8
    CCountedPointer<CEnginePrimitiveGroupManager> PrimitiveGroupManager; // +0x2e0
    CCountedPointer<CEnginePrimitiveChangerManager> PrimitiveChangerManager; // +0x2e8
    CCountedPointer<CEngineClothRenderer> ClothRenderer;       // +0x2f0
    CCountedPointer<CEnginePrimitiveManagerParticleLineGroup> ParticleLineGroupManager; // +0x2f8
    CCountedPointer<CEnginePrimitiveManagerParticleMeshGroup> ParticleMeshGroupManager; // +0x300
    CCountedPointer<CEnginePrimitiveManagerParticleSpriteGroup> ParticleSpriteGroupManager; // +0x308
    CCountedPointer<CEnginePrimitiveManagerParticleSpriteTrailGroup> ParticleSpriteTrailGroupManager; // +0x310
    CCountedPointer<CEnginePrimitiveManagerParticleGroup> ParticleGroupManager; // +0x318
    CCountedPointer<CEnginePrimitiveManagerDecal> DecalManager; // +0x320
    CCountedPointer<CEnginePrimitiveManagerParticleDecalGroup> DecalGroupManager; // +0x328
    CCountedPointer<CEnginePrimitiveManagerWeatherMask> WeatherMaskManager; // +0x330
    CArray<CEngineScene*> SceneList;                                      // +0x338
    float MaxPreloadRadius;                                               // +0x344
    float MinPreloadRadius;                                               // +0x348
    float MaxPreloadMipmapTolerance;                                      // +0x34c
#elif defined(FABLE_RETAIL_CENGINEPRIMITIVERENDERER_PASS22_DRAWDISTANCE)
private:
    // Both PDB member names; native00B3204F/+338 loop and00B32084/+290 read.
    unsigned char _pad_0x274[0x290-0x274];
    CCountedPointer<CEnginePrimitiveManagerRepeatedStaticMeshes> RepeatedStaticMeshManager;
    unsigned char _pad_0x298[0x338-0x298];
    CArray<CEngineScene*> SceneList;
    unsigned char _pad_0x344[0x350-0x344];
#elif defined(FABLE_RETAIL_PASS22_STATIC_MESH_RENDER)
private:
 // Both PDBs: original CCountedPointer<CEngineClothRenderer> member; native00BA1861 reads+2F0.
 unsigned char _pad_0x274[0x2f0-0x274];
 CCountedPointer<CEngineClothRenderer> ClothRenderer;
 unsigned char _pad_0x2f8[0x350-0x2f8];
#elif defined(FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SCENELIST)
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_COLLECTPRIMITIVESTATSFORAREA_ONE
    // Opt-in (row 0x00B321B0): Ego_r.pdb and FableWin.pdb ?CollectPrimitiveStatsForArea@CEnginePrimitiveRenderer@@QBEXAAV?$map@KK...@std@@
    // ABVC2DBoxF@@W4EEnginePrimitiveStatIndex@@K@Z. Declaration only.
    void CollectPrimitiveStatsForArea(std::map<unsigned long, unsigned long>& stats, const class C2DBoxF& area, enum EEnginePrimitiveStatIndex index, unsigned long flags) const;
#endif
    // Nested opt-in (chunk 892, row 0x00B482A0 CEngineLightingManager ctor): Ego_r.pdb SceneList (CArray<CEngineScene*>) at the
    // retail +0x338 (the generated Ego_r model below, retail STLport sizes); every primitive manager's constructor is handed it
    // (0x00B482AC `add eax,338h ; push eax` before CEnginePrimitiveManager::CEnginePrimitiveManager 0x00BACDB0).
private:
    unsigned char _pad_0x274[0x338 - 0x274];    // +0x274 members not modelled yet
public:
    CArray<CEngineScene*> SceneList;            // +0x338
private:
    unsigned char _pad_0x344[0x350 - 0x344];    // +0x344 members not modelled yet
#elif defined(FABLE_RETAIL_CENGINEPRIMITIVERENDERER_STATICMESHMANAGER)
    // Overlay opt-in (chunk 2011, rows 0x00BF12A0 / 0x00BF18B0 CEnginePrimitiveRenderUtil::AddGeneratedObjects): Ego_r.pdb
    // StaticMeshManager (CCountedPointer<CEnginePrimitiveManagerStaticMeshes>) at the retail +0x280 (the generated Ego_r model below,
    // StaticMeshManager_Data) and FableWin.pdb ?GetStaticMeshManager@CEnginePrimitiveRenderer@@QBEAAVCEnginePrimitiveManagerStaticMeshes@@XZ
    // (no Ego_r.pdb or Fable.exe copy: inline, the Data word read in place, 0x00BF17C5 `mov ecx,[edx+280h]`, then the manager's
    // CEnginePrimitiveManagerStaticMeshesBase::AddStaticMesh 0x00BA0FC0 is called directly).
private:
    unsigned char _pad_0x274[0x280 - 0x274];    // +0x274 members not modelled yet
    CCountedPointer<CEnginePrimitiveManagerStaticMeshes> StaticMeshManager;   // +0x280
    unsigned char _pad_0x288[0x350 - 0x288];    // +0x288 members not modelled yet
public:
    CEnginePrimitiveManagerStaticMeshes& GetStaticMeshManager() const { return *StaticMeshManager; }
#else
private:
    unsigned char _pad_0x274[0xdc];             // +0x274 members not modelled yet (Ego_r.pdb names; retail STLport sizes)
#endif
};
FABLE_STATIC_ASSERT_AT(65, sizeof(CEnginePrimitiveRenderer) == 0x350);
#else // generated flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CEnginePrimitiveRenderer = 0x358.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CEnginePrimitiveRenderer = 0x350.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CCPPointerInfo;
class CEngineClothRenderer;
class CEnginePrimitiveChangerManager;
class CEnginePrimitiveGroupManager;
class CEnginePrimitiveManagerAnimatedMeshes;
class CEnginePrimitiveManagerDecal;
class CEnginePrimitiveManagerFlareSprites;
class CEnginePrimitiveManagerGameMeshes;
class CEnginePrimitiveManagerLines;
class CEnginePrimitiveManagerParticleDecalGroup;
class CEnginePrimitiveManagerParticleGroup;
class CEnginePrimitiveManagerParticleLineGroup;
class CEnginePrimitiveManagerParticleMeshGroup;
class CEnginePrimitiveManagerParticleSpriteGroup;
class CEnginePrimitiveManagerParticleSpriteTrailGroup;
class CEnginePrimitiveManagerRepeatedStaticMeshes;
class CEnginePrimitiveManagerRepeatedZSprites;
class CEnginePrimitiveManagerSpriteTrails;
class CEnginePrimitiveManagerSprites;
class CEnginePrimitiveManagerStaticMeshes;
class CEnginePrimitiveManagerText;
class CEnginePrimitiveManagerWeaponTrails;
class CEnginePrimitiveManagerWeatherMask;
class CEnginePrimitiveOcclusionGroupManager;

#pragma pack(push, 1)
class CEnginePrimitiveRenderer {
public:
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
    // Opt-in (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb publics
    // ?UpdateRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z
    // and ?UpdateRepeatedZSprite@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z
    // (forwarders to the repeated-mesh / repeated-z-sprite managers). Declarations only: no layout change.
    void UpdateRepeatedStaticMesh(const CEnginePrimitiveHandle& handle,
                                  const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc& desc);      // 0x00B31FE0
    void UpdateRepeatedZSprite(const CEnginePrimitiveHandle& handle,
                               const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc);        // 0x00B32000
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDREPEATED
    // Opt-in (rows 0x00B32F70, 0x00B32FF0; needs the forward declarations of _UPDATEREPEATED): Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change.
    CEnginePrimitiveHandle AddRepeatedStaticMesh(const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc& desc);       // 0x00B32F70
    CEnginePrimitiveHandle AddRepeatedZSprite(const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc);         // 0x00B32FF0
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDSTATICMESH
    // Opt-in (wf1 row 0x00BFA920): Ego_r.pdb / FableWin.pdb
    // ?AddStaticMesh@CEnginePrimitiveRenderer@@QAE?AVCEnginePrimitiveHandle@@PBVC3DMeshInfo@@0ABVCMatrix3x4@@MABVCEngineFadeDistance@@JABVCRGBColour@@JM_NK@Z
    // 0x00B32F20 (declaration only; no layout change).
    class CEnginePrimitiveHandle AddStaticMesh(const class C3DMeshInfo*, const class C3DMeshInfo*, const class CMatrix3x4&, float,
                                               const class CEngineFadeDistance&, long, const class CRGBColour&, long, float, bool,
                                               unsigned long);
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDPRIMITIVE
    // NF150 opt-in (row 0x00B32E90): Ego_r.pdb / FableWin.pdb ?AddPrimitive@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitive@@@Z, the
    // tail-jump target of CEngine::AddPrimitive 0x00B23BB0 (`ret 4`). Declaration only; no layout change.
    void AddPrimitive(const class CEnginePrimitive& primitive);                                                  // 0x00B32E90
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SETPERSISTENTPRIMITIVE
    // NF150 opt-in (row 0x00B32E90, its callee): Ego_r.pdb / FableWin.pdb
    // ?SetPersistentPrimitive@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@ABVCEnginePrimitive@@K_N@Z (landed 0x00B324A0, `ret 10h`).
    // Declaration only.
    void SetPersistentPrimitive(class CEnginePrimitiveHandle& handle, const class CEnginePrimitive& primitive, unsigned long flags,
                                bool nonPersistent);                                                             // 0x00B324A0
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SETPRIMITIVEANIMATION
    // NF150 opt-in (row 0x00B31E90): Ego_r.pdb / FableWin.pdb
    // ?SetPrimitiveAnimation@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@ABVCEnginePrimitiveAnimation@@@Z (target of
    // CEngine::SetPrimitiveAnimation 0x00B23BE0, `ret 8`). Declaration only.
    void SetPrimitiveAnimation(class CEnginePrimitiveHandle& handle, const class CEnginePrimitiveAnimation& animation);   // 0x00B31E90
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SETPRIMITIVEPOSITION
    // NF150 opt-in (row 0x00B31EC0): Ego_r.pdb / FableWin.pdb
    // ?SetPrimitivePosition@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@ABVCEnginePrimitivePosition@@@Z (target of
    // CEngine::SetPrimitivePosition 0x00B23BF0, `ret 8`). Declaration only.
    void SetPrimitivePosition(class CEnginePrimitiveHandle& handle, const class CEnginePrimitivePosition& position);   // 0x00B31EC0
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDCHILDPRIMITIVE
    // NF150 opt-in (row 0x00B31EF0): Ego_r.pdb / FableWin.pdb
    // ?AddChildPrimitive@CEnginePrimitiveRenderer@@QAEKAAVCEnginePrimitiveHandle@@ABVCEnginePrimitive@@K@Z (target of
    // CEngine::AddChildPrimitive 0x00B23C20, `ret 0Ch`). Declaration only.
    unsigned long AddChildPrimitive(class CEnginePrimitiveHandle& handle, const class CEnginePrimitive& primitive,
                                    unsigned long flags);                                                        // 0x00B31EF0
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SETCHILDPRIMITIVE
    // NF150 opt-in (rows 0x00B31F20 / 0x00B31F70): Ego_r.pdb / FableWin.pdb, both overloads
    // ?SetChildPrimitive@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@K0ABVCEnginePrimitive@@K@Z (five arguments, `ret 14h`,
    // target of CEngine::SetChildPrimitive 0x00B23C30) and ?SetChildPrimitive@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@KABVCEnginePrimitive@@K@Z
    // (four arguments, `ret 10h`, target of 0x00B23C50). Declarations only.
    void SetChildPrimitive(class CEnginePrimitiveHandle& handle, unsigned long id, class CEnginePrimitiveHandle& childHandle,
                           const class CEnginePrimitive& primitive, unsigned long flags);                        // 0x00B31F20
    void SetChildPrimitive(class CEnginePrimitiveHandle& handle, unsigned long id, const class CEnginePrimitive& primitive,
                           unsigned long flags);                                                                 // 0x00B31F70
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_GETCHILDPRIMITIVEHANDLE
    // NF150 opt-in (row 0x00B31F50): Ego_r.pdb / FableWin.pdb
    // ?GetChildPrimitiveHandle@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@K0@Z (target of CEngine::GetChildPrimitiveHandle
    // 0x00B23C40, `ret 0Ch`). Declaration only.
    void GetChildPrimitiveHandle(class CEnginePrimitiveHandle& handle, unsigned long id, class CEnginePrimitiveHandle& childHandle);   // 0x00B31F50
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_CLEARCHILDPRIMITIVE
    // NF150 opt-in (row 0x00B31FA0): Ego_r.pdb / FableWin.pdb ?ClearChildPrimitive@CEnginePrimitiveRenderer@@QAEXAAVCEnginePrimitiveHandle@@K@Z
    // (target of CEngine::ClearChildPrimitive 0x00B23C60, `ret 8`). Declaration only.
    void ClearChildPrimitive(class CEnginePrimitiveHandle& handle, unsigned long id);                          // 0x00B31FA0
#endif
    void*                                            __vftable; // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char                                    _pad_0x04[0x4]; // +0x04
    unsigned char                                    _pad_0x08[0x4]; // +0x08
    unsigned char                                    _pad_0x0c[0x4]; // +0x0c
    unsigned char                                    _pad_0x10[0x4]; // +0x10
    unsigned char                                    _pad_0x14[0x4]; // +0x14
    unsigned char                                    _pad_0x18[0x4]; // +0x18
    unsigned char                                    _pad_0x1c[0x4]; // +0x1c
    unsigned char                                    _pad_0x20[0x4]; // +0x20
    unsigned char                                    _pad_0x24[0x4]; // +0x24
    unsigned char                                    _pad_0x28[0x4]; // +0x28
    unsigned char                                    _pad_0x2c[0x4]; // +0x2c
    unsigned char                                    _pad_0x30[0x4]; // +0x30
    unsigned char                                    _pad_0x34[0x4]; // +0x34
    unsigned char                                    _pad_0x38[0x4]; // +0x38
    unsigned char                                    _pad_0x3c[0x4]; // +0x3c
    unsigned char                                    _pad_0x40[0x4]; // +0x40
    unsigned char                                    _pad_0x44[0x4]; // +0x44
    unsigned char                                    _pad_0x48[0x4]; // +0x48
    unsigned char                                    _pad_0x4c[0x4]; // +0x4c
    unsigned char                                    _pad_0x50[0x4]; // +0x50
    unsigned char                                    _pad_0x54[0x4]; // +0x54
    unsigned char                                    _pad_0x58[0x4]; // +0x58
    unsigned char                                    _pad_0x5c[0x4]; // +0x5c
    unsigned char                                    _pad_0x60[0x4]; // +0x60
    unsigned char                                    _pad_0x64[0x4]; // +0x64
    unsigned char                                    _pad_0x68[0x4]; // +0x68
    unsigned char                                    _pad_0x6c[0x4]; // +0x6c
    unsigned char                                    _pad_0x70[0x4]; // +0x70
    unsigned char                                    _pad_0x74[0x4]; // +0x74
    unsigned char                                    _pad_0x78[0x4]; // +0x78
    unsigned char                                    _pad_0x7c[0x4]; // +0x7c
    unsigned char                                    _pad_0x80[0x4]; // +0x80
    unsigned char                                    _pad_0x84[0x4]; // +0x84
    unsigned char                                    _pad_0x88[0x4]; // +0x88
    unsigned char                                    _pad_0x8c[0x4]; // +0x8c
    unsigned char                                    _pad_0x90[0x4]; // +0x90
    unsigned char                                    _pad_0x94[0x4]; // +0x94
    unsigned char                                    _pad_0x98[0x4]; // +0x98
    unsigned char                                    _pad_0x9c[0x4]; // +0x9c
    unsigned char                                    _pad_0xa0[0x4]; // +0xa0
    unsigned char                                    _pad_0xa4[0x4]; // +0xa4
    unsigned char                                    _pad_0xa8[0x4]; // +0xa8
    unsigned char                                    _pad_0xac[0x4]; // +0xac
    unsigned char                                    _pad_0xb0[0x4]; // +0xb0
    unsigned char                                    _pad_0xb4[0x4]; // +0xb4
    unsigned char                                    _pad_0xb8[0x4]; // +0xb8
    unsigned char                                    _pad_0xbc[0x4]; // +0xbc
    unsigned char                                    _pad_0xc0[0x4]; // +0xc0
    unsigned char                                    _pad_0xc4[0x4]; // +0xc4
    unsigned char                                    _pad_0xc8[0x4]; // +0xc8
    unsigned char                                    _pad_0xcc[0x4]; // +0xcc
    unsigned char                                    _pad_0xd0[0x4]; // +0xd0
    unsigned char                                    _pad_0xd4[0x4]; // +0xd4
    unsigned char                                    _pad_0xd8[0x4]; // +0xd8
    unsigned char                                    _pad_0xdc[0x4]; // +0xdc
    unsigned char                                    _pad_0xe0[0x4]; // +0xe0
    unsigned char                                    _pad_0xe4[0x4]; // +0xe4
    unsigned char                                    _pad_0xe8[0x4]; // +0xe8
    unsigned char                                    _pad_0xec[0x4]; // +0xec
    unsigned char                                    _pad_0xf0[0x4]; // +0xf0
    unsigned char                                    _pad_0xf4[0x4]; // +0xf4
    unsigned char                                    _pad_0xf8[0x4]; // +0xf8
    unsigned char                                    _pad_0xfc[0x4]; // +0xfc
    unsigned char                                    _pad_0x100[0x4]; // +0x100
    unsigned char                                    _pad_0x104[0x4]; // +0x104
    unsigned char                                    _pad_0x108[0x4]; // +0x108
    unsigned char                                    _pad_0x10c[0x4]; // +0x10c
    unsigned char                                    _pad_0x110[0x4]; // +0x110
    unsigned char                                    _pad_0x114[0x4]; // +0x114
    unsigned char                                    _pad_0x118[0x4]; // +0x118
    unsigned char                                    _pad_0x11c[0x4]; // +0x11c
    unsigned char                                    _pad_0x120[0x4]; // +0x120
    unsigned char                                    _pad_0x124[0x4]; // +0x124
    unsigned char                                    _pad_0x128[0x4]; // +0x128
    unsigned char                                    _pad_0x12c[0x4]; // +0x12c
    unsigned char                                    _pad_0x130[0x4]; // +0x130
    unsigned char                                    _pad_0x134[0x4]; // +0x134
    unsigned char                                    _pad_0x138[0x4]; // +0x138
    unsigned char                                    _pad_0x13c[0x4]; // +0x13c
    unsigned char                                    _pad_0x140[0x4]; // +0x140
    unsigned char                                    _pad_0x144[0x4]; // +0x144
    unsigned char                                    _pad_0x148[0x4]; // +0x148
    unsigned char                                    _pad_0x14c[0x4]; // +0x14c
    unsigned char                                    _pad_0x150[0x4]; // +0x150
    unsigned char                                    _pad_0x154[0x4]; // +0x154
    unsigned char                                    _pad_0x158[0x4]; // +0x158
    unsigned char                                    _pad_0x15c[0x4]; // +0x15c
    unsigned char                                    _pad_0x160[0x4]; // +0x160
    unsigned char                                    _pad_0x164[0x4]; // +0x164
    unsigned char                                    _pad_0x168[0x4]; // +0x168
    unsigned char                                    _pad_0x16c[0x4]; // +0x16c
    unsigned char                                    _pad_0x170[0x4]; // +0x170
    unsigned char                                    _pad_0x174[0x4]; // +0x174
    unsigned char                                    _pad_0x178[0x4]; // +0x178
    unsigned char                                    _pad_0x17c[0x4]; // +0x17c
    unsigned char                                    _pad_0x180[0x4]; // +0x180
    unsigned char                                    _pad_0x184[0x4]; // +0x184
    unsigned char                                    _pad_0x188[0x4]; // +0x188
    unsigned char                                    _pad_0x18c[0x4]; // +0x18c
    unsigned char                                    _pad_0x190[0x4]; // +0x190
    unsigned char                                    _pad_0x194[0x4]; // +0x194
    unsigned char                                    _pad_0x198[0x4]; // +0x198
    unsigned char                                    _pad_0x19c[0x4]; // +0x19c
    unsigned char                                    _pad_0x1a0[0x4]; // +0x1a0
    unsigned char                                    _pad_0x1a4[0x4]; // +0x1a4
    unsigned char                                    _pad_0x1a8[0x4]; // +0x1a8
    unsigned char                                    _pad_0x1ac[0x4]; // +0x1ac
    unsigned char                                    _pad_0x1b0[0x4]; // +0x1b0
    unsigned char                                    _pad_0x1b4[0x4]; // +0x1b4
    unsigned char                                    _pad_0x1b8[0x4]; // +0x1b8
    unsigned char                                    _pad_0x1bc[0x4]; // +0x1bc
    unsigned char                                    _pad_0x1c0[0x4]; // +0x1c0
    unsigned char                                    _pad_0x1c4[0x4]; // +0x1c4
    unsigned char                                    _pad_0x1c8[0x4]; // +0x1c8
    unsigned char                                    _pad_0x1cc[0x4]; // +0x1cc
    unsigned char                                    _pad_0x1d0[0x4]; // +0x1d0
    unsigned char                                    _pad_0x1d4[0x4]; // +0x1d4
    unsigned char                                    _pad_0x1d8[0x4]; // +0x1d8
    unsigned char                                    _pad_0x1dc[0x4]; // +0x1dc
    unsigned char                                    _pad_0x1e0[0x4]; // +0x1e0
    unsigned char                                    _pad_0x1e4[0x4]; // +0x1e4
    unsigned char                                    _pad_0x1e8[0x4]; // +0x1e8
    unsigned char                                    _pad_0x1ec[0x4]; // +0x1ec
    unsigned char                                    _pad_0x1f0[0x4]; // +0x1f0
    unsigned char                                    _pad_0x1f4[0x4]; // +0x1f4
    unsigned char                                    _pad_0x1f8[0x4]; // +0x1f8
    unsigned char                                    _pad_0x1fc[0x4]; // +0x1fc
    unsigned char                                    _pad_0x200[0x4]; // +0x200
    unsigned char                                    _pad_0x204[0x4]; // +0x204
    unsigned char                                    _pad_0x208[0x4]; // +0x208
    unsigned char                                    _pad_0x20c[0x4]; // +0x20c
    unsigned char                                    _pad_0x210[0x4]; // +0x210
    unsigned char                                    _pad_0x214[0x4]; // +0x214
    unsigned char                                    _pad_0x218[0x4]; // +0x218
    unsigned char                                    _pad_0x21c[0x4]; // +0x21c
    unsigned char                                    _pad_0x220[0x4]; // +0x220
    unsigned char                                    _pad_0x224[0x4]; // +0x224
    unsigned char                                    _pad_0x228[0x4]; // +0x228
    unsigned char                                    _pad_0x22c[0x4]; // +0x22c
    unsigned char                                    _pad_0x230[0x4]; // +0x230
    unsigned char                                    _pad_0x234[0x4]; // +0x234
    unsigned char                                    _pad_0x238[0x4]; // +0x238
    unsigned char                                    _pad_0x23c[0x4]; // +0x23c
    unsigned char                                    _pad_0x240[0x4]; // +0x240
    unsigned char                                    _pad_0x244[0x4]; // +0x244
    unsigned char                                    _pad_0x248[0x4]; // +0x248
    unsigned char                                    _pad_0x24c[0x4]; // +0x24c
    unsigned char                                    _pad_0x250[0x4]; // +0x250
    unsigned char                                    _pad_0x254[0x4]; // +0x254
    unsigned char                                    _pad_0x258[0x4]; // +0x258
    unsigned char                                    _pad_0x25c[0x4]; // +0x25c
    unsigned char                                    _pad_0x260[0x4]; // +0x260
    unsigned char                                    _pad_0x264[0x4]; // +0x264
    unsigned char                                    _pad_0x268[0x4]; // +0x268
    unsigned char                                    _pad_0x26c[0x4]; // +0x26c
    unsigned char                                    _pad_0x270[0x4]; // +0x270
    unsigned char                                    PrimitiveManagers[0xc];  // +0x274 CArray<CCountedPointer<CEnginePrimitiveManager>_>
    CEnginePrimitiveManagerStaticMeshes*             StaticMeshManager_Data; // +0x280 CCountedPointer<CEnginePrimitiveManagerStaticMeshes>::Data
    CCPPointerInfo*                                  StaticMeshManager_Info; // +0x284 CCountedPointer<CEnginePrimitiveManagerStaticMeshes>::Info
    CEnginePrimitiveManagerAnimatedMeshes*           AnimatedMeshManager_Data; // +0x288 CCountedPointer<CEnginePrimitiveManagerAnimatedMeshes>::Data
    CCPPointerInfo*                                  AnimatedMeshManager_Info; // +0x28c CCountedPointer<CEnginePrimitiveManagerAnimatedMeshes>::Info
    CEnginePrimitiveManagerRepeatedStaticMeshes*     RepeatedStaticMeshManager_Data; // +0x290 CCountedPointer<CEnginePrimitiveManagerRepeatedStaticMeshes>::Data
    CCPPointerInfo*                                  RepeatedStaticMeshManager_Info; // +0x294 CCountedPointer<CEnginePrimitiveManagerRepeatedStaticMeshes>::Info
    CEnginePrimitiveManagerRepeatedZSprites*         RepeatedZSpriteManager_Data; // +0x298 CCountedPointer<CEnginePrimitiveManagerRepeatedZSprites>::Data
    CCPPointerInfo*                                  RepeatedZSpriteManager_Info; // +0x29c CCountedPointer<CEnginePrimitiveManagerRepeatedZSprites>::Info
    CEnginePrimitiveManagerSprites*                  SpriteManager_Data; // +0x2a0 CCountedPointer<CEnginePrimitiveManagerSprites>::Data
    CCPPointerInfo*                                  SpriteManager_Info; // +0x2a4 CCountedPointer<CEnginePrimitiveManagerSprites>::Info
    CEnginePrimitiveManagerFlareSprites*             FlareSpriteManager_Data; // +0x2a8 CCountedPointer<CEnginePrimitiveManagerFlareSprites>::Data
    CCPPointerInfo*                                  FlareSpriteManager_Info; // +0x2ac CCountedPointer<CEnginePrimitiveManagerFlareSprites>::Info
    CEnginePrimitiveManagerWeaponTrails*             WeaponTrailManager_Data; // +0x2b0 CCountedPointer<CEnginePrimitiveManagerWeaponTrails>::Data
    CCPPointerInfo*                                  WeaponTrailManager_Info; // +0x2b4 CCountedPointer<CEnginePrimitiveManagerWeaponTrails>::Info
    CEnginePrimitiveManagerSpriteTrails*             SpriteTrailManager_Data; // +0x2b8 CCountedPointer<CEnginePrimitiveManagerSpriteTrails>::Data
    CCPPointerInfo*                                  SpriteTrailManager_Info; // +0x2bc CCountedPointer<CEnginePrimitiveManagerSpriteTrails>::Info
    CEnginePrimitiveManagerLines*                    LineManager_Data; // +0x2c0 CCountedPointer<CEnginePrimitiveManagerLines>::Data
    CCPPointerInfo*                                  LineManager_Info; // +0x2c4 CCountedPointer<CEnginePrimitiveManagerLines>::Info
    CEnginePrimitiveManagerText*                     TextManager_Data; // +0x2c8 CCountedPointer<CEnginePrimitiveManagerText>::Data
    CCPPointerInfo*                                  TextManager_Info; // +0x2cc CCountedPointer<CEnginePrimitiveManagerText>::Info
    CEnginePrimitiveManagerGameMeshes*               GameMeshManager_Data; // +0x2d0 CCountedPointer<CEnginePrimitiveManagerGameMeshes>::Data
    CCPPointerInfo*                                  GameMeshManager_Info; // +0x2d4 CCountedPointer<CEnginePrimitiveManagerGameMeshes>::Info
    CEnginePrimitiveOcclusionGroupManager*           OcclusionGroupManager_Data; // +0x2d8 CCountedPointer<CEnginePrimitiveOcclusionGroupManager>::Data
    CCPPointerInfo*                                  OcclusionGroupManager_Info; // +0x2dc CCountedPointer<CEnginePrimitiveOcclusionGroupManager>::Info
    CEnginePrimitiveGroupManager*                    PrimitiveGroupManager_Data; // +0x2e0 CCountedPointer<CEnginePrimitiveGroupManager>::Data
    CCPPointerInfo*                                  PrimitiveGroupManager_Info; // +0x2e4 CCountedPointer<CEnginePrimitiveGroupManager>::Info
    CEnginePrimitiveChangerManager*                  PrimitiveChangerManager_Data; // +0x2e8 CCountedPointer<CEnginePrimitiveChangerManager>::Data
    CCPPointerInfo*                                  PrimitiveChangerManager_Info; // +0x2ec CCountedPointer<CEnginePrimitiveChangerManager>::Info
    CEngineClothRenderer*                            ClothRenderer_Data; // +0x2f0 CCountedPointer<CEngineClothRenderer>::Data
    CCPPointerInfo*                                  ClothRenderer_Info; // +0x2f4 CCountedPointer<CEngineClothRenderer>::Info
    CEnginePrimitiveManagerParticleLineGroup*        ParticleLineGroupManager_Data; // +0x2f8 CCountedPointer<CEnginePrimitiveManagerParticleLineGroup>::Data
    CCPPointerInfo*                                  ParticleLineGroupManager_Info; // +0x2fc CCountedPointer<CEnginePrimitiveManagerParticleLineGroup>::Info
    CEnginePrimitiveManagerParticleMeshGroup*        ParticleMeshGroupManager_Data; // +0x300 CCountedPointer<CEnginePrimitiveManagerParticleMeshGroup>::Data
    CCPPointerInfo*                                  ParticleMeshGroupManager_Info; // +0x304 CCountedPointer<CEnginePrimitiveManagerParticleMeshGroup>::Info
    CEnginePrimitiveManagerParticleSpriteGroup*      ParticleSpriteGroupManager_Data; // +0x308 CCountedPointer<CEnginePrimitiveManagerParticleSpriteGroup>::Data
    CCPPointerInfo*                                  ParticleSpriteGroupManager_Info; // +0x30c CCountedPointer<CEnginePrimitiveManagerParticleSpriteGroup>::Info
    CEnginePrimitiveManagerParticleSpriteTrailGroup* ParticleSpriteTrailGroupManager_Data; // +0x310 CCountedPointer<CEnginePrimitiveManagerParticleSpriteTrailGroup>::Data
    CCPPointerInfo*                                  ParticleSpriteTrailGroupManager_Info; // +0x314 CCountedPointer<CEnginePrimitiveManagerParticleSpriteTrailGroup>::Info
    CEnginePrimitiveManagerParticleGroup*            ParticleGroupManager_Data; // +0x318 CCountedPointer<CEnginePrimitiveManagerParticleGroup>::Data
    CCPPointerInfo*                                  ParticleGroupManager_Info; // +0x31c CCountedPointer<CEnginePrimitiveManagerParticleGroup>::Info
    CEnginePrimitiveManagerDecal*                    DecalManager_Data; // +0x320 CCountedPointer<CEnginePrimitiveManagerDecal>::Data
    CCPPointerInfo*                                  DecalManager_Info; // +0x324 CCountedPointer<CEnginePrimitiveManagerDecal>::Info
    CEnginePrimitiveManagerParticleDecalGroup*       DecalGroupManager_Data; // +0x328 CCountedPointer<CEnginePrimitiveManagerParticleDecalGroup>::Data
    CCPPointerInfo*                                  DecalGroupManager_Info; // +0x32c CCountedPointer<CEnginePrimitiveManagerParticleDecalGroup>::Info
    CEnginePrimitiveManagerWeatherMask*              WeatherMaskManager_Data; // +0x330 CCountedPointer<CEnginePrimitiveManagerWeatherMask>::Data
    CCPPointerInfo*                                  WeatherMaskManager_Info; // +0x334 CCountedPointer<CEnginePrimitiveManagerWeatherMask>::Info
    unsigned char                                    SceneList[0xc];  // +0x338 CArray<CEngineScene_*>
    float                                            MaxPreloadRadius; // +0x344
    float                                            MinPreloadRadius; // +0x348
    float                                            MaxPreloadMipmapTolerance; // +0x34c
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(323, sizeof(CEnginePrimitiveRenderer) == 0x350);
FABLE_STATIC_ASSERT_AT(324, offsetof(CEnginePrimitiveRenderer, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(325, offsetof(CEnginePrimitiveRenderer, PrimitiveManagers) == 0x274);
FABLE_STATIC_ASSERT_AT(326, offsetof(CEnginePrimitiveRenderer, StaticMeshManager_Data) == 0x280);
FABLE_STATIC_ASSERT_AT(327, offsetof(CEnginePrimitiveRenderer, StaticMeshManager_Info) == 0x284);
FABLE_STATIC_ASSERT_AT(328, offsetof(CEnginePrimitiveRenderer, AnimatedMeshManager_Data) == 0x288);
FABLE_STATIC_ASSERT_AT(329, offsetof(CEnginePrimitiveRenderer, AnimatedMeshManager_Info) == 0x28c);
FABLE_STATIC_ASSERT_AT(330, offsetof(CEnginePrimitiveRenderer, RepeatedStaticMeshManager_Data) == 0x290);
FABLE_STATIC_ASSERT_AT(331, offsetof(CEnginePrimitiveRenderer, RepeatedStaticMeshManager_Info) == 0x294);
FABLE_STATIC_ASSERT_AT(332, offsetof(CEnginePrimitiveRenderer, RepeatedZSpriteManager_Data) == 0x298);
FABLE_STATIC_ASSERT_AT(333, offsetof(CEnginePrimitiveRenderer, RepeatedZSpriteManager_Info) == 0x29c);
FABLE_STATIC_ASSERT_AT(334, offsetof(CEnginePrimitiveRenderer, SpriteManager_Data) == 0x2a0);
FABLE_STATIC_ASSERT_AT(335, offsetof(CEnginePrimitiveRenderer, SpriteManager_Info) == 0x2a4);
FABLE_STATIC_ASSERT_AT(336, offsetof(CEnginePrimitiveRenderer, FlareSpriteManager_Data) == 0x2a8);
FABLE_STATIC_ASSERT_AT(337, offsetof(CEnginePrimitiveRenderer, FlareSpriteManager_Info) == 0x2ac);
FABLE_STATIC_ASSERT_AT(338, offsetof(CEnginePrimitiveRenderer, WeaponTrailManager_Data) == 0x2b0);
FABLE_STATIC_ASSERT_AT(339, offsetof(CEnginePrimitiveRenderer, WeaponTrailManager_Info) == 0x2b4);
FABLE_STATIC_ASSERT_AT(340, offsetof(CEnginePrimitiveRenderer, SpriteTrailManager_Data) == 0x2b8);
FABLE_STATIC_ASSERT_AT(341, offsetof(CEnginePrimitiveRenderer, SpriteTrailManager_Info) == 0x2bc);
FABLE_STATIC_ASSERT_AT(342, offsetof(CEnginePrimitiveRenderer, LineManager_Data) == 0x2c0);
FABLE_STATIC_ASSERT_AT(343, offsetof(CEnginePrimitiveRenderer, LineManager_Info) == 0x2c4);
FABLE_STATIC_ASSERT_AT(344, offsetof(CEnginePrimitiveRenderer, TextManager_Data) == 0x2c8);
FABLE_STATIC_ASSERT_AT(345, offsetof(CEnginePrimitiveRenderer, TextManager_Info) == 0x2cc);
FABLE_STATIC_ASSERT_AT(346, offsetof(CEnginePrimitiveRenderer, GameMeshManager_Data) == 0x2d0);
FABLE_STATIC_ASSERT_AT(347, offsetof(CEnginePrimitiveRenderer, GameMeshManager_Info) == 0x2d4);
FABLE_STATIC_ASSERT_AT(348, offsetof(CEnginePrimitiveRenderer, OcclusionGroupManager_Data) == 0x2d8);
FABLE_STATIC_ASSERT_AT(349, offsetof(CEnginePrimitiveRenderer, OcclusionGroupManager_Info) == 0x2dc);
FABLE_STATIC_ASSERT_AT(350, offsetof(CEnginePrimitiveRenderer, PrimitiveGroupManager_Data) == 0x2e0);
FABLE_STATIC_ASSERT_AT(351, offsetof(CEnginePrimitiveRenderer, PrimitiveGroupManager_Info) == 0x2e4);
FABLE_STATIC_ASSERT_AT(352, offsetof(CEnginePrimitiveRenderer, PrimitiveChangerManager_Data) == 0x2e8);
FABLE_STATIC_ASSERT_AT(353, offsetof(CEnginePrimitiveRenderer, PrimitiveChangerManager_Info) == 0x2ec);
FABLE_STATIC_ASSERT_AT(354, offsetof(CEnginePrimitiveRenderer, ClothRenderer_Data) == 0x2f0);
FABLE_STATIC_ASSERT_AT(355, offsetof(CEnginePrimitiveRenderer, ClothRenderer_Info) == 0x2f4);
FABLE_STATIC_ASSERT_AT(356, offsetof(CEnginePrimitiveRenderer, ParticleLineGroupManager_Data) == 0x2f8);
FABLE_STATIC_ASSERT_AT(357, offsetof(CEnginePrimitiveRenderer, ParticleLineGroupManager_Info) == 0x2fc);
FABLE_STATIC_ASSERT_AT(358, offsetof(CEnginePrimitiveRenderer, ParticleMeshGroupManager_Data) == 0x300);
FABLE_STATIC_ASSERT_AT(359, offsetof(CEnginePrimitiveRenderer, ParticleMeshGroupManager_Info) == 0x304);
FABLE_STATIC_ASSERT_AT(360, offsetof(CEnginePrimitiveRenderer, ParticleSpriteGroupManager_Data) == 0x308);
FABLE_STATIC_ASSERT_AT(361, offsetof(CEnginePrimitiveRenderer, ParticleSpriteGroupManager_Info) == 0x30c);
FABLE_STATIC_ASSERT_AT(362, offsetof(CEnginePrimitiveRenderer, ParticleSpriteTrailGroupManager_Data) == 0x310);
FABLE_STATIC_ASSERT_AT(363, offsetof(CEnginePrimitiveRenderer, ParticleSpriteTrailGroupManager_Info) == 0x314);
FABLE_STATIC_ASSERT_AT(364, offsetof(CEnginePrimitiveRenderer, ParticleGroupManager_Data) == 0x318);
FABLE_STATIC_ASSERT_AT(365, offsetof(CEnginePrimitiveRenderer, ParticleGroupManager_Info) == 0x31c);
FABLE_STATIC_ASSERT_AT(366, offsetof(CEnginePrimitiveRenderer, DecalManager_Data) == 0x320);
FABLE_STATIC_ASSERT_AT(367, offsetof(CEnginePrimitiveRenderer, DecalManager_Info) == 0x324);
FABLE_STATIC_ASSERT_AT(368, offsetof(CEnginePrimitiveRenderer, DecalGroupManager_Data) == 0x328);
FABLE_STATIC_ASSERT_AT(369, offsetof(CEnginePrimitiveRenderer, DecalGroupManager_Info) == 0x32c);
FABLE_STATIC_ASSERT_AT(370, offsetof(CEnginePrimitiveRenderer, WeatherMaskManager_Data) == 0x330);
FABLE_STATIC_ASSERT_AT(371, offsetof(CEnginePrimitiveRenderer, WeatherMaskManager_Info) == 0x334);
FABLE_STATIC_ASSERT_AT(372, offsetof(CEnginePrimitiveRenderer, SceneList) == 0x338);
FABLE_STATIC_ASSERT_AT(373, offsetof(CEnginePrimitiveRenderer, MaxPreloadRadius) == 0x344);
FABLE_STATIC_ASSERT_AT(374, offsetof(CEnginePrimitiveRenderer, MinPreloadRadius) == 0x348);
FABLE_STATIC_ASSERT_AT(375, offsetof(CEnginePrimitiveRenderer, MaxPreloadMipmapTolerance) == 0x34c);

#endif // FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#endif // FABLE_ENGINE_CENGINEPRIMITIVERENDERER_H
