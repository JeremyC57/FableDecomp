// C3DMeshLODInfo::C3DMeshLODInfo(const C3DMeshInfo* info, unsigned long lod) -- CResource base, this class's vtable, two empty counted
//   pointers, owner and LOD index stored, UsedMeshStats false
// Leaf: ??0C3DMeshLODInfo@@AAE@PBVC3DMeshInfo@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A24430, length 64 bytes with its padding (51 bytes of code).
// Callees: 0x009FBEC0 CResource::CResource()
// Name: Ego_r.pdb and FableWin.pdb, private (C3DMeshInfo creates the objects). Both PDBs have it in lib_mesh_data_bank.obj, among the
//   ordinary functions of that file.
// Unit: three functions of that file in the order of Fable.exe, this constructor, C3DMeshInfo::BeginLoadingStats 0x00A24A80 and
//   C3DMeshInfo::BeginLoading 0x00A256F0. The compiler expands the constructor in both. The notes on the two stand in their rows, which
//   include this file.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CMESHDATABANK_GETANIMATIONMANAGER
#define FABLE_RETAIL_CMESHDATABANK_STATS_LOADING_PASS33
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CBANKFILEASYNC_GETASYNCENTRY
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESH2_HELPERPOINTS
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_C3DMESHLODINFO_CTOR_DECL
#define FABLE_RETAIL_C3DMESHINFO_LOADSTATS
#define FABLE_RETAIL_C3DMESHINFO_ISLOADED
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshLODInfo.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CBankFileAsyncEntry.h"
#include "engine/CResourceList.h"
extern long MeshLoadingPriority;   // 0x01397240 ?MeshLoadingPriority@@3JA (Ego_r.pdb / FableWin.pdb / Ego_d names; a long)

C3DMeshLODInfo::C3DMeshLODInfo(const C3DMeshInfo* info, unsigned long lod)
    : MeshInfo(const_cast<C3DMeshInfo*>(info)), LOD(static_cast<unsigned char>(lod)), UsedMeshStats(false)
{
}

void C3DMeshInfo::BeginLoadingStats(bool) const
{
    if (MeshData.IsNull()) {
        MeshData.Reset(new CMeshData);
        MeshData->MeshID = GetBank()->AllocateMeshID();
    }
    else if (GetBestCurrentDetailLevel() != (unsigned long)-1)
        return;
    CCountedPointer<CBankFileAsyncEntry> entry = GetBank()->GetAsyncEntry(GetIndex());
    unsigned long offset = 0;
    unsigned long size = entry->GetDataSize();
    for (unsigned long i = 0; HasLOD(i); ++i) {
        offset += LODDataSizes[i];
        size -= LODDataSizes[i];
    }
    CIVCountedPointer<C3DMeshLODInfo>& stats = MeshData->MeshStats;
    stats.Reset(new C3DMeshLODInfo(this, 4));
    stats->FileData = entry->BeginReadDataAutoAlloc(offset, size, static_cast<EThreadedFilePriority>(MeshLoadingPriority));
    GetBank()->GetMeshResourceBank().AddToLoadingQueue(*stats.Get());
    stats->SetResourceSize(stats->Sizeof());
}

void C3DMeshInfo::BeginLoading(unsigned long lod, bool, bool urgent) const
{
    if (lod > 3)
        lod = 3;
    while (LODDataSizes[lod] == 0)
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
    CIVCountedPointer<C3DMeshLODInfo>& mesh = MeshData->LODMeshes[lod];
    mesh.Reset(new C3DMeshLODInfo(this, lod));
    EThreadedFilePriority priority = static_cast<EThreadedFilePriority>(MeshLoadingPriority);
    if (urgent)
        priority = THREADED_FILE_PRIORITY_HIGH;
    mesh->FileData = entry->BeginReadDataAutoAlloc(offset, size, priority);
    GetBank()->GetMeshResourceBank().AddToLoadingQueue(*mesh.Get());
    mesh->SetResourceSize(mesh->Sizeof());
}

namespace {   // Fidelity: scaffolding, not retail: the instance makes VC7.1 emit ~CMeshData 0x00A2B6F0, which the deleting destructor 0x00A2B6D0 then calls; never called
template <class Data> struct Emit { static void One(Data* data) { new Data; data->Data::~Data(); } };
}
template struct Emit<C3DMeshInfo::CMeshData>;
