// C3DMeshInfo::RemoveLOD(unsigned long, bool) const -- drop one LOD's mesh info (index 4 = the stats slot); optionally keep a stats-capable LOD as the mesh stats
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A249A0, length 208 bytes (`ret 8`).
// MESH LAYER: Ego_r.pdb ?RemoveLOD@C3DMeshInfo@@ABEXK_N@Z.
// Callees: C3DMeshLODInfo::ConvertToMeshStats @ 0x00A24870, the pointee's virtual Delete (slot 1, +4) at count zero.
// Layout (PDB, agrees with retail): C3DMeshInfo::MeshData +0xc (CIVCountedPointer<CMeshData>); CMeshData LODMeshes[4] +8
// (CIVCountedPointer<C3DMeshLODInfo>), MeshStats +0x18; C3DMeshLODInfo IVRefCount +4, UsedMeshStats (bool) +0x31.
// Shape: the intrusive pointer's inline `= 0` (release, clear, store) and `= other` (skip when equal, release, clear, store,
// add-ref with no null test: the LOD was dereferenced already); a local copy of the LOD keeps it alive across the reset.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a249a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?RemoveLOD@C3DMeshInfo@@ABEXK_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANKENTRY_LODINFO_FRIEND
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESHSTATS_MESHGENERATORS
#define FABLE_RETAIL_C3DMESH2_HELPERPOINTS
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_TEXTUREPOOL_RESIZE_PASS30
#define FABLE_RETAIL_MESH_STATS_PASS33
#include "engine/CBankFileAsyncData.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/C3DMeshLODInfo.h"

void C3DMeshInfo::RemoveLOD(unsigned long lod, bool keep_as_mesh_stats) const
{
    if (lod == 4) {
        MeshData->MeshStats.Reset(0);
        return;
    }
    CIVCountedPointer<C3DMeshLODInfo> info = MeshData->LODMeshes[lod];
    MeshData->LODMeshes[lod].Reset(0);
    if (keep_as_mesh_stats && info->UsedMeshStats && MeshData->MeshStats.IsNull()) {
        MeshData->MeshStats = info;
        info->ConvertToMeshStats();
    }
}
