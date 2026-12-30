// C3DMeshInfo::GetMeshStats() -- the mesh's stats: from the stats LOD or any loaded LOD that already has a mesh, else load the stats synchronously (with an "Asset Wait" progress line) and build them
// Name (NF143, q4942 / q4943): ListRemove 0x009FBFB0 / ListInsert 0x009FBF90 are private CResource members in Ego_r.pdb / FableWin.pdb
//   (?ListRemove@CResource@@AAEXXZ / ?ListInsert@CResource@@AAEXPAV1@0@Z); the row's local CResource declares them private and the
//   touch (FableWin.pdb's inline CResource::TouchResource body) is a public inline CResource member, the 0x00A262B0 form (was public
//   QAE declarations and a Touch on the derived class).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount are the header CCPPointerInfo's (same offsets).
// Retail @ 0x00A25530, 439 bytes (`ret 4`, hidden result). Callees: BeginLoadingStats(bool) 0x00A24A80, DisplayProgress
//   0x009E9F40, CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0, CBankFileAsyncData::WaitUntilFinished 0x009D5B60,
//   CResource::AddToResourceList 0x009FC440 (manifest "CTCActivationTrigger::OnKill" is propagated), SetAsUnloadable
//   0x009FBF50, ListRemove 0x009FBFB0 / ListInsert 0x009FBF90, the LOD's virtual Build (slot 5) and Delete (slot 1).
// Shape: both LOD walks test an inline `IsLODPresent(i)` predicate (`i < 4 && LODDataSizes[i]`) -- it keeps retail's
//   unrotated loop (`cmp ecx,4 ; jae` at the top, `jmp` back); the plain `&&` condition is rotated. The resource
//   touch is a `__forceinline` move-to-tail (a plain inline member is called out of line here). The fallback LOD index
//   is an inline returning -1 when nothing is loaded (retail reads LODMeshes[-1]); the build keeps the LOD alive with
//   an explicit ref-count bump and reloads straight into MeshStats when the build released the last reference.
// Layout: engine/C3DMeshInfo.h MeshData +0xc, LODDataSizes[4] +0x50; CMeshData LODMeshes[4] +8, MeshStats +0x18 (landed
//   RemoveLOD 0x00A249A0); engine/C3DMeshLODInfo.h is a CResource (list +8, LastUsedFrame +0x18) with Mesh +0x1c
//   (CCountedPointer<C3DMesh2>), FileData +0x24, UsedMeshStats +0x31 -- modelled locally for the polymorphic base.
// Name fix (agentNF6 2026-11-10): CResource::RemoveFromResourceList 0x009FC440 (?RemoveFromResourceList@CResource@@QAEXXZ, Ego_r.pdb / FableWin.pdb; body: if the resource is in a list (+8), the list unlinks it, call 0x009FC020).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a25530 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetMeshStats@C3DMeshInfo@@QBE?AV?$CCountedPointer@$$CBVC3DMeshStats@@@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESH2_HELPERPOINTS
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_C3DMESHINFO_GETMESHSTATS
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_C3DMESHINFO_LOADSTATS
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_CMESHDATABANK_GETANIMATIONMANAGER
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_SET_AS_UNLOADABLE_PASS33
#define FABLE_RETAIL_C3DMESHLODINFO_STATS_ACCESS_PASS33
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshLODInfo.h"
#include "engine/CResourceList.h"
#include "engine/C3DMeshInfo.h"
#include "fable_string.h"
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString& text, float progress, bool a, bool b); }
CCountedPointer<const C3DMeshStats> C3DMeshInfo::GetMeshStats() const
{
    bool load = true;
    if (!MeshData.IsNull()) {
        C3DMeshLODInfo* stats = MeshData->MeshStats.Get();
        if (stats) {
            if (stats->Mesh.Data) {
                stats->TouchResource();
                return stats->Mesh;
            }
            load = false;
        }
        for (unsigned long i = 0; HasLOD(i); ++i) {
            C3DMeshLODInfo* lod = MeshData->LODMeshes[i].Get();
            if (lod) {
                if (lod->Mesh.Data) {
                    lod->TouchResource();
                    lod->UsedMeshStats = true;
                    return lod->Mesh;
                }
                load = false;
            }
        }
    }
    if (load)
        BeginLoadingStats(true);
    C3DMeshLODInfo* info = MeshData->MeshStats.Get();
    if (!info)
        info = MeshData->LODMeshes[GetBestCurrentDetailLevel()].Get();
    NProgressDisplay::DisplayProgress("Asset Wait: Mesh Stats", -1.0f, false, false);
    info->FileData.Data->WaitUntilFinished();
    info->RemoveFromResourceList();
    ++info->IVRefCount;
    info->OnResourceLoaded();
    if (--info->IVRefCount == 0) {
        info->Delete();
        BeginLoadingStats(true);
        info = MeshData->MeshStats.Get();
        info->FileData.Data->WaitUntilFinished();
        info->RemoveFromResourceList();
        info->OnResourceLoaded();
    }
    info->SetAsUnloadable();
    info->UsedMeshStats = true;
    return info->Mesh;
}
