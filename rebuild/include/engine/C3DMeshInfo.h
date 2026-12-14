#ifndef FABLE_ENGINE_C3DMESHINFO_H
#define FABLE_ENGINE_C3DMESHINFO_H
#ifdef FABLE_RETAIL_CMESHDATABANKENTRY
// Retail opt-in (chunk 749, row 0x005502E0 NUISystem::CMesh::Draw): RTTI .?AVC3DMeshInfo@@ : CMeshDataBankEntry (rtti_bases.tsv);
// the members after the base (Ego_r.pdb +0xC..+0x60) stay opaque here.
#include "rebuild_abi.h"
#include "engine/CMeshDataBankEntry.h"
#ifdef FABLE_RETAIL_C3DMESHINFO_GETMESHSTATS
#include "engine/CCountedPointer.h"
class C3DMeshStats;
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#include "engine/C3DBoundingBox.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/CIVCountedPointer.h"
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_LOADSTATS
class C3DAnimationManager;
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_BEGINLOADINGTEXTURES
enum EBankLoadPriority;                                                  // MS forward enum (Ego_r.pdb)
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_GETMESH
#include "engine/CCountedPointer.h"
class C3DMesh2;
class CGraphicDataBank;
#endif
#ifdef FABLE_RETAIL_MESH_LOD_ACCESS_PASS33
class C3DMeshLODInfo;
#endif
class C3DMeshInfo : public CMeshDataBankEntry {
public:
#ifdef FABLE_RETAIL_C3DMESHINFO_DESTRUCTOR
    virtual ~C3DMeshInfo();
#endif
#ifdef FABLE_RETAIL_LOCAL_DETAIL_MESH_CTOR_PASS29
    // Ego_r and FableWin agree on this public constructor with two unsigned longs and a mesh bank.
    C3DMeshInfo(unsigned long, unsigned long, CMeshDataBank*);
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_ISLOADED
    // Chunk Q28 (row 0x004BE3E0 CTCGraphicAppearance::IsResourcesLoaded): Ego_r.pdb ?IsLoaded@C3DMeshInfo@@QBE_NXZ (retail 0x00A23E40)
    // and ?BeginLoading@C3DMeshInfo@@QBEXK_N0@Z (retail 0x00A256F0), both out of line. Declarations only: no layout change.
    bool IsLoaded() const;                                               // 0x00A23E40
    void BeginLoading(unsigned long priority, bool wait, bool load_textures) const;   // 0x00A256F0
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_PHYSICSMESH
    // Chunk Q28 (row 0x006B05A0 CTCPhysicsBase::CreatePPhysicsMeshInfo): Ego_r.pdb ?HasPhysicsMesh@C3DMeshInfo@@QBE_NXZ (retail
    // 0x00A23C40) and ?PeekPhysicsMesh@C3DMeshInfo@@QBEPBVCPhysicsMeshInfo@@XZ (retail 0x00A24A70), both out of line.
    // Declarations only: no layout change.
    bool HasPhysicsMesh() const;                                         // 0x00A23C40
    const class CPhysicsMeshInfo* PeekPhysicsMesh() const;               // 0x00A24A70
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_GETMESHSTATS
    CCountedPointer<const C3DMeshStats> GetMeshStats()const;
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_LOADSTATS
    // Retail opt-in (chunk Q21, row 0x00B39080 CEngineInternalAttachedPrimitive::GetParentTransformAnimatedMesh): Ego_r.pdb
    // ?IsLoadedStats@C3DMeshInfo@@QBE_NXZ (retail 0x00A23E80) and ?BeginLoadingStats@C3DMeshInfo@@QBEX_N@Z (retail 0x00A24A80), both
    // out of line; FableWin.pdb ?GetAnimationManager@C3DMeshInfo@@QBEAAVC3DAnimationManager@@XZ (0x02D86EB0; no Ego_r.pdb or retail
    // copy: the caller reads Bank +0x04 then the bank's AnimationManager +0x3C0 in place, 0x00B39111..0x00B39117). Needs
    // FABLE_RETAIL_CMESHDATABANK_GETANIMATIONMANAGER. Declarations and an inline body only: no layout change.
    bool IsLoadedStats() const;                                          // 0x00A23E80
    void BeginLoadingStats(bool high_priority) const;                    // 0x00A24A80
    C3DAnimationManager& GetAnimationManager() const { return PeekBank()->GetAnimationManager(); }
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_GETMESH
    // Retail opt-in (chunk 1021, row 0x00BEC680 CEngineInternalPrimitiveMeshBase::CollectStats): Ego_r.pdb
    // ?GetMesh@C3DMeshInfo@@QBE_NAAV?$CCountedPointer@$$CBVC3DMesh2@@@@KK@Z (0x00B62470 = retail 0x00A25E70, out of line) and the
    // FableWin.pdb inline ?PeekTextureBank@C3DMeshInfo@@QBEPBVCGraphicDataBank@@XZ (0x02E77A90; the caller reads Bank +0x04, then
    // the bank's TextureBank, in place: 0x00BEC74A). Needs FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK. No layout change.
    bool GetMesh(CCountedPointer<const C3DMesh2>& mesh, unsigned long lod, unsigned long flags) const;   // 0x00A25E70
#if defined(FABLE_RETAIL_C3DMESHINFO_PEEKTEXTUREBANK_MEMBER) || defined(FABLE_RETAIL_C3DMESHINFO_PEEKTEXTUREBANK_DIRECT)
    // Nested opt-in (agentC8, rows 0x00BB30A0 / 0x00BB3E80): FableWin.pdb's debug PeekTextureBank is 10 instructions / 25 bytes = the bank's
    // TextureBank (+0x3D4) read in place (`PeekBank()->TextureBank`); the GetTextureBank() call form is 11 / 26. Same release bytes.
    // FABLE_RETAIL_C3DMESHINFO_PEEKTEXTUREBANK_DIRECT (wfA5, row 0x00B9AC30): the same text (+0x3D4, disp32; plain VC7.1 /Od of it
    // 10 / 25, fwsize SAME).
    const CGraphicDataBank* PeekTextureBank() const { return PeekBank()->TextureBank; }
#else
    const CGraphicDataBank* PeekTextureBank() const { return PeekBank()->GetTextureBank(); }
#endif
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_BEGINLOADINGTEXTURES
    // Retail opt-in (chunk 2059, row 0x00BC25F0; the r3013 NAME_FIXES spelling; also rows 0x00B9A4A0 / 0x00BA6FF0): Ego_r.pdb
    // ?BeginLoadingTextures@C3DMeshInfo@@QBEXW4EBankLoadPriority@@@Z (donor 0x00B5FEA0 between HasPhysicsMesh and AreTexturesLoaded =
    // retail 0x00A23C50, an empty `ret 4` between 0x00A23C40 / 0x00A23C60).
    void BeginLoadingTextures(EBankLoadPriority priority) const;          // 0x00A23C50
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_ARETEXTURESLOADED
    // Opt-in (NF53, round 7, rows 0x00B9CE10 / 0x00BD1F70): Ego_r.pdb ?AreTexturesLoaded@C3DMeshInfo@@QBE_NXZ (donor 0x00B5FEB0, right after
    // BeginLoadingTextures 0x00B5FEA0 = retail 0x00A23C50); retail 0x00A23C60 is `mov al,1 ; ret` (textures always resident on PC); no
    // C3DMeshInfo::IsBuilt in either PDB. Declaration only: no layout change.
    bool AreTexturesLoaded() const;                                      // 0x00A23C60
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_LODERROR
    // Retail opt-in (chunk 2028, rows 0x00B9A4A0 CEnginePrimitiveManagerRepeatedStaticMeshes::RenderPrimitive / 0x00BA6FF0): FableWin.pdb
    // inline ?GetLODError@C3DMeshInfo@@QBEMK@Z (no Ego_r.pdb or Fable.exe copy; LODErrors +0x40 read in place, 0x00B9A64A). Needs
    // FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX (the typed private members). No layout change.
    float GetLODError(unsigned long lod) const { return LODErrors[lod]; }
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
    // Retail opt-in (wf8, row 0x00B81F30 CEngineClothSimulationStaticMesh::RunSimulation; needs FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX):
    // FableWin.pdb inline ?HasLOD@C3DMeshInfo@@QBE_NK@Z and ?GetBestCurrentDetailLevel@C3DMeshInfo@@QBEKXZ (the first present LOD whose
    // CMeshData::LODMeshes pointer is set, else -1; expanded at 0x00B81F67 and 0x00B82138), and the nested pointee C3DMeshInfo::CMeshData
    // defined after the class (Ego_r.pdb CMeshData: CIVCountedPointeeBase +0, CIVCountedPointer<C3DMeshLODInfo> LODMeshes[4] +0x08,
    // MeshStats +0x18, MeshID +0x1c). No layout change.
    bool HasLOD(unsigned long lod) const { return lod < 4 && LODDataSizes[lod] != 0; }
    unsigned long GetBestCurrentDetailLevel() const;
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
    C3DBoundingBox GetBoundingBox()const{return BoundingBox;}
#ifdef FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
    // Retail opt-in (Codex pass18): FableWin GetBoundingSphere returns original stored sphere by value.
    C3DBoundingSphere GetBoundingSphere()const{return BoundingSphere;}
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_SAFEBOUNDINGRADIUS
    // Opt-in (egod e07, row 0x00BCF040): FableWin.pdb ?GetSafeBoundingRadius@C3DMeshInfo@@QBEMXZ, inline in retail (SafeBoundingRadius +0x38
    // read in place, 0x00BCF195). Body only.
    float GetSafeBoundingRadius()const{return SafeBoundingRadius;}
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_RESET
    // FableWin 0313C360, called before both four-element fills in C3DMeshInfo::Reset.
    unsigned long GetMaxLODs() const { return 4; }
    // Ego_r 00B62910 and FableWin 0313E7B0; RTTI slot 2 precedes Reset at slot 3.
    virtual unsigned long Sizeof() const;
#endif
private:
#ifdef FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
    friend class CMeshDataBank;
    void SetPhysicsMeshIndex(unsigned long index) { PhysicsMeshIndex = index; }
    void SetBoundingVolumes(const C3DBoundingSphere& sphere, const C3DBoundingBox& box) { BoundingSphere = sphere; BoundingBox = box; }
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_RESET
    virtual void Reset();
#endif
#ifdef FABLE_RETAIL_MESH_LOD_ACCESS_PASS33
    C3DMeshLODInfo* GetLODInfo(unsigned long lod) const;
#endif
#ifdef FABLE_RETAIL_MESH_STATS_PASS33
    void RemoveLOD(unsigned long lod, bool keep_as_mesh_stats) const;
#endif
    class CMeshData;
#ifdef FABLE_RETAIL_CMESHDATABANK_STATS_LOADING_PASS33
    mutable
#endif
    CIVCountedPointer<CMeshData> MeshData;
    C3DBoundingBox BoundingBox;
    C3DBoundingSphere BoundingSphere;
    float SafeBoundingRadius;
    long PhysicsMeshIndex;
    float LODErrors[4];
    unsigned long LODDataSizes[4];
#else
    unsigned char _body_0x0c[0x60 - 0xc];                               // +0x0c MeshData, BoundingBox, BoundingSphere, ...
#endif
#ifdef FABLE_RETAIL_C3DMESHINFO_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x00A23C70: ?FreeDeviceSpecificResources@C3DMeshInfo@@UAEXXZ (Ego_r.pdb + FableWin.pdb)
public:
    virtual void FreeDeviceSpecificResources();
private:
#endif
};
FABLE_STATIC_ASSERT_AT(104, sizeof(C3DMeshInfo) == 0x60);
#ifdef FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
class C3DMeshLODInfo;
class C3DMeshInfo::CMeshData : public CIVCountedPointeeBase {
public:
    CIVCountedPointer<C3DMeshLODInfo> LODMeshes[4];                      // +0x08
    CIVCountedPointer<C3DMeshLODInfo> MeshStats;                         // +0x18
    unsigned long MeshID;                                                // +0x1c
};
inline unsigned long C3DMeshInfo::GetBestCurrentDetailLevel() const
{
    if (!MeshData.IsNull()) {
        for (unsigned long i = 0; HasLOD(i); ++i)
            if (!MeshData->LODMeshes[i].IsNull())
                return i;
    }
    return (unsigned long)-1;
}
#endif
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof C3DMeshInfo = 0x60.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CIVCountedPointeeBase;

#pragma pack(push, 1)
class C3DMeshInfo {
public:
    void*                  __vftable;                        // +0x00 vptr, or first dword of a flattened base subobject
    long                   f4;                               // +0x04 retail-only long (previous header)
    unsigned char          _pad_0x08[0x4];                   // +0x08
    CIVCountedPointeeBase* MeshData_Object;                  // +0x0c CIVCountedPointer<C3DMeshInfo::CMeshData>::Object
    unsigned char          BoundingBox[0x18];                // +0x10 C3DBoundingBox
    unsigned char          BoundingSphere[0x10];             // +0x28 C3DBoundingSphere
    float                  SafeBoundingRadius;               // +0x38
    long                   PhysicsMeshIndex;                 // +0x3c
    float                  LODErrors[4];                     // +0x40
    unsigned long          LODDataSizes[4];                  // +0x50
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(150, sizeof(C3DMeshInfo) == 0x60);
FABLE_STATIC_ASSERT_AT(151, offsetof(C3DMeshInfo, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(152, offsetof(C3DMeshInfo, f4) == 0x4);
FABLE_STATIC_ASSERT_AT(153, offsetof(C3DMeshInfo, MeshData_Object) == 0xc);
FABLE_STATIC_ASSERT_AT(154, offsetof(C3DMeshInfo, BoundingBox) == 0x10);
FABLE_STATIC_ASSERT_AT(155, offsetof(C3DMeshInfo, BoundingSphere) == 0x28);
FABLE_STATIC_ASSERT_AT(156, offsetof(C3DMeshInfo, SafeBoundingRadius) == 0x38);
FABLE_STATIC_ASSERT_AT(157, offsetof(C3DMeshInfo, PhysicsMeshIndex) == 0x3c);
FABLE_STATIC_ASSERT_AT(158, offsetof(C3DMeshInfo, LODErrors) == 0x40);
FABLE_STATIC_ASSERT_AT(159, offsetof(C3DMeshInfo, LODDataSizes) == 0x50);

#endif
#endif // FABLE_ENGINE_C3DMESHINFO_H
