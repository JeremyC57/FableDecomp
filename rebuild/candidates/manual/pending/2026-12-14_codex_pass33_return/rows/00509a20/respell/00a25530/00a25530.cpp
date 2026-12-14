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
void __fastcall DisplayProgress(const CCharString&,bool,float,bool);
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
    DisplayProgress("Asset Wait: Mesh Stats", false, -1.0f, false);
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