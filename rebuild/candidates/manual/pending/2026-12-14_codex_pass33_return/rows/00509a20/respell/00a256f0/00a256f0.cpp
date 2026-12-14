#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
// Leaf: ?BeginLoading@C3DMeshInfo@@QBEXK_N0@Z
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
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CMESHDATABANK_STATS_LOADING_PASS33
#define FABLE_RETAIL_TEXTUREPOOL_RESIZE_PASS30
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CBANKFILEASYNC_GETASYNCENTRY
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_C3DMESHINFO_ISLOADED
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#include "engine/CMeshDataBank.h"
#include "engine/CBankFileAsyncEntry.h"
#include "engine/C3DMeshLODInfo.h"
#include "engine/C3DMeshInfo.h"

extern long MeshLoadingPriority;

void C3DMeshInfo::BeginLoading(unsigned long lod, bool, bool urgent) const
{
    if (lod > 3)
        lod = 3;
    while (!LODDataSizes[lod])
        --lod;
    if (!MeshData.IsNull() && !MeshData->LODMeshes[lod].IsNull()) {
        MeshData->LODMeshes[lod]->TouchResource();
        return;
    }
    unsigned long size = LODDataSizes[lod];
    if (MeshData.IsNull()) {
        MeshData.Reset(new CMeshData);
        MeshData->MeshID = GetBank()->AllocateMeshID();
    }
    CCountedPointer<CBankFileAsyncEntry> entry = GetBank()->GetAsyncEntry(GetIndex());
    unsigned long offset = 0;
    for (unsigned long i = 0; i < lod; ++i)
        offset += LODDataSizes[i];
    CIVCountedPointer<C3DMeshLODInfo>& slot = MeshData->LODMeshes[lod];
    slot.Reset(new C3DMeshLODInfo(this, lod));
    EThreadedFilePriority priority = static_cast<EThreadedFilePriority>(MeshLoadingPriority);
    if (urgent)
        priority = THREADED_FILE_PRIORITY_HIGH;
    slot->FileData = entry->BeginReadDataAutoAlloc(offset, size, priority);
    GetBank()->GetMeshResourceBank().AddToLoadingQueue(*slot);
    slot->SetResourceSize(slot->Sizeof());
}
