#ifndef FABLE_ENGINE_CENGINESCENE_H
#define FABLE_ENGINE_CENGINESCENE_H
// Original class, both PDBs and native RTTI012A3E68: CBaseClassNonCopyable.
// Native constructor00B94A80 confirms 12-byte maps and fields below; donor maps are16.
#include "engine/CBaseClassNonCopyable.h"
#include "fable_string.h"
#include "engine/CEnginePrimitiveEnums.h"
class CEngineInternalPrimitiveBase;
#ifdef FABLE_RETAIL_CENGINESCENE_RENDERSCENE
#include "engine/EEngineOcclusionLayer.h"
class CEngineCamera;
class CShadowClipVolume;
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_RESETSTATS_ONE
#include "stlport/fable_map.h"
#include "engine/CEngineSceneRenderStats.h"
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_GETMAPAT
// Opt-in (hand3c, row 0x00B94BF0 CEngineScene::GetMapAt): MapList typed as Ego_r.pdb's map<long, map<long, CCountedPointer<CEngineSceneMap> > >
// (12 bytes in retail STLport: the landed outer / inner map rows 0x00B98850 / 0x00B981F0, and the out-of-line subscripts 0x00B988E0 /
// 0x00B97C10 that GetMapAt calls) and the public ?GetMapAt@CEngineScene@@QAEAAVCEngineSceneMap@@ABVC2DVector@@@Z (Ego_r + FableWin).
// No layout change.
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class CEngineSceneMap;
class C2DVector;
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_RENDERSTATS
// Opt-in (rows 0x00B94060 / 0x00B942A0 / 0x00B943F0): RenderStats typed as in the comment of the member, and the two private list
// renderers that the three rows call. No layout change.
#include "stlport/fable_map.h"
#include "engine/CEngineSceneRenderStats.h"
class CEngineCamera;
class CShadowClipVolume;
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_UPDATESTATS
// Opt-in (row 0x00B94D30): Ego_r.pdb record, 12 bytes, public members; the member UpdateStats below with its type. No layout change.
class CEngineSceneUpdateStats {
public:
#ifdef FABLE_RETAIL_CENGINESCENE_RESETSTATS_ONE
    CEngineSceneUpdateStats() : StaticPrimitivesAdded(0), MovingPrimitivesAdded(0), NonPersistentPrimitives(0) {}   // FableWin.pdb ??0CEngineSceneUpdateStats@@QAE@XZ
#endif
    unsigned long StaticPrimitivesAdded, MovingPrimitivesAdded, NonPersistentPrimitives;   // +00,+04,+08
};
#endif
class CEngineScene : public CBaseClassNonCopyable {
public:
    void RenderEntireScene(EEngineRenderLayer layer);
    void InvalidateBoundingBoxesAndDrawDistances(); // Ego_r00A46C40/FableWin02E21B80; native00B93500
#ifdef FABLE_RETAIL_CENGINESCENE_RESETSTATS_ONE
    // Opt-in (row 0x00B93DF0): Ego_r.pdb and FableWin.pdb ?ResetStats@CEngineScene@@QAEXXZ. Declaration only.
    void ResetStats();
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_CTOR
    // Opt-in (row 0x00B33B50): ??0CEngineScene@@QAE@MKMMABVCCharString@@@Z (all three PDBs). Declaration only: no layout change.
    CEngineScene(float map_size, unsigned long max_map_levels, float max_primitive_cell_size_ratio, float max_average_primitives_per_cell,
                 const CCharString& name);                                   // 0x00B94A80
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_ENUMERATESCENE
    // Opt-in (row 0x00B320A0): Ego_r.pdb / FableWin.pdb ?EnumerateScene@CEngineScene@@QAEXAAVCEngineSceneEnumerator@@@Z, out of line in retail. Declaration only.
public:
    void EnumerateScene(class CEngineSceneEnumerator& enumerator);       // 0x00B93290
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_ADDPRIMITIVE
    // Opt-in (rows 0x00B94D30, 0x00BACDD0, 0x00B9AB30): Ego_r.pdb / FableWin.pdb ?AddPrimitive@CEngineScene@@QAEXAAVCEngineInternalPrimitiveBase@@K@Z. Declaration only.
    void AddPrimitive(CEngineInternalPrimitiveBase& primitive, unsigned long flags);   // 0x00B94D30
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_FRAMEEND
    // Opt-in (LF3 link-first, 2026-12-19, row 0x00B94A30): Ego_r.pdb + FableWin.pdb ?FrameEnd@CEngineScene@@QAEXXZ (public) and the private
    // ?ClearNonPersistent@CEngineScene@@AAEXXZ (retail 0x00B91980) it tail-calls; the per-frame update it calls first (retail 0x00B948E0) is
    // declared with its landed self spelling ?ForEachUpdate@CEngineScene@@QAEXXZ (no PDB name found). Declarations only: no layout change.
    void FrameEnd();                                                         // 0x00B94A30
    void ForEachUpdate();                                                    // 0x00B948E0 (landed spelling)
private:
    void ClearNonPersistent();                                               // 0x00B91980
public:
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_RENDERSCENE
    // Opt-in (wfh1 WH1D, F568-4, row 0x00B33010 CEnginePrimitiveRenderer::Render): Ego_r.pdb / FableWin.pdb publics
    // ?RenderScene@CEngineScene@@QAEXW4EEngineRenderLayer@@ABVCEngineCamera@@@Z (Ego_r 0x00A46EA0 / FableWin 0x02E1DB90; retail 0x00B93F40),
    // ?RenderSceneShadowBuffer@CEngineScene@@QAEXW4EEngineRenderLayer@@ABVCShadowClipVolume@@@Z (0x00A46FC0 / 0x02E1E050; retail 0x00B94060)
    // and ?RenderSceneAndCheckVisibility@CEngineScene@@QAEXW4EEngineRenderLayer@@ABVCEngineCamera@@W4EEngineOcclusionLayer@@_N@Z
    // (0x00A47270 / 0x02E1E7E0; retail 0x00B942A0); each is a landed self. Declarations only: no layout change.
    void RenderScene(EEngineRenderLayer layer, const CEngineCamera& camera);                                   // 0x00B93F40
    void RenderSceneShadowBuffer(EEngineRenderLayer layer, const CShadowClipVolume& clip_volume);              // 0x00B94060
    void RenderSceneAndCheckVisibility(EEngineRenderLayer layer, const CEngineCamera& camera,
                                       EEngineOcclusionLayer occlusion_layer, bool check_visibility);          // 0x00B942A0
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_PRELOADPRIMITIVES
    // hand3c opt-in (row 0x00B328C0 CEnginePrimitiveRenderer::LoadNewScene): Ego_r.pdb / FableWin.pdb ?PreloadPrimitives@CEngineScene@@QAE_N...K@Z
    // overloads (camera / bounding sphere / shadow clip volume + position), out of line in retail. Declarations only: no layout change.
    bool PreloadPrimitives(const class CEngineCamera& camera, unsigned long flags);                                         // 0x00B92F80
    bool PreloadPrimitives(const class C3DBoundingSphere& sphere, unsigned long flags);                                     // 0x00B92E50
    bool PreloadPrimitives(const class CShadowClipVolume& clip_volume, const class C3DVector& position, unsigned long flags); // 0x00B930A0
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_GETMAXAVERAGEPRIMITIVESPERCELL
    // hand2c opt-in (row 0x00B947E0 CEngineSceneMap::Update): FableWin.pdb ?GetMaxAveragePrimitivesPerCell@CEngineScene@@QBEMXZ
    // (0x02E1C840; Ego_d.pdb CEngineScene field list: public, const, float), inline in retail (0x00B9480A `fdiv [ecx+54h]`).
    float GetMaxAveragePrimitivesPerCell() const { return MaxAveragePrimitivesPerCell; }
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_GETMAPAT
    CEngineSceneMap& GetMapAt(const C2DVector& world_pos);                    // 0x00B94BF0
private:
    std::map<long, std::map<long, CCountedPointer<CEngineSceneMap> > > MapList;   // +04
#else
private:
    unsigned char MapList[12]; // +04 nested map<long,map<long,CCountedPointer<CEngineSceneMap> > >
#endif
    float MapSize, OneOverMapSize; // +10,+14
    unsigned long MaxMapLevels, MapsRenderLayerMask; // +18,+1C
    CEngineInternalPrimitiveBase* FirstMovingPrimitive; // +20
    CEngineInternalPrimitiveBase* FirstNonPersistentPrimitive; // +24
    CCharString Name; // +28
#ifdef FABLE_RETAIL_CENGINESCENE_RENDERSTATS
    void RenderPrimitiveList(CEngineInternalPrimitiveBase* first, EEngineRenderLayer layer, const CEngineCamera& camera, CEngineSceneRenderStats& stats);   // 0x00B91760
    void RenderPrimitiveListToShadowBuffer(CEngineInternalPrimitiveBase* first, EEngineRenderLayer layer, const CShadowClipVolume& volume, CEngineSceneRenderStats& stats);   // 0x00B917E0
#endif
#if defined(FABLE_RETAIL_CENGINESCENE_RESETSTATS_ONE) || defined(FABLE_RETAIL_CENGINESCENE_RENDERSTATS)
    std::map<EEngineRenderLayer, CEngineSceneRenderStats> RenderStats; // +2C
#else
    unsigned char RenderStats[12]; // +2C map<EEngineRenderLayer,CEngineSceneRenderStats>
#endif
#ifdef FABLE_RETAIL_CENGINESCENE_UPDATESTATS
    CEngineSceneUpdateStats UpdateStats; // +38
#else
    unsigned char UpdateStats[12]; // +38 CEngineSceneUpdateStats
#endif
    unsigned long CurrentOcclusionMask, OcclusionGroupDelay, OcclusionMinGroupSize; // +44,+48,+4C
    float MaxPrimitiveCellSizeRatio, MaxAveragePrimitivesPerCell; // +50,+54
    unsigned long PreloadFramesMoving; // +58
};
FABLE_STATIC_ASSERT_AT(26, sizeof(CEngineScene)==0x5c);
#endif
