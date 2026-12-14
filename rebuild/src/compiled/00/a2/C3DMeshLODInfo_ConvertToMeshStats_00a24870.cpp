// C3DMeshLODInfo::ConvertToMeshStats() -- turns this LOD into the stats-only LOD 4: the mesh drops its geometry, the resource is unlinked, re-sized and re-added to the owner's resource list, which then frees space
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A24870, length 113 bytes.
// Callees: 0x00A8B3A0 C3DMesh2::ConvertToMeshStats, 0x009FC440 CResource::RemoveFromResourceList (`if (m_pList)
// m_pList->Remove(this)`, propagated label "CTCActivationTrigger::OnKill"), 0x00A893C0 C3DMesh2::Sizeof,
// 0x009D5620 CBankFileAsyncData::Sizeof, 0x009FBF20 CResource::SetResourceSize, 0x009FBFE0
// CResourceList::AddResource, 0x009FC4F0 CResourceList::MakeFreeSpace(0).
// Layout: engine/C3DMeshLODInfo.h (PDB agrees: Mesh +0x1c, FileData +0x24, MeshInfo +0x2c, LOD +0x30,
// sizeof 0x34); the CResource base sits at +0. The mesh info's word at +4 (the PDB header's `f4`) is its
// owning bank, whose resource list is at +0x1f0.
// Shape: the size is the landed C3DMeshLODInfo::Sizeof (0x00A42AF0) inlined: two `p ? p->Sizeof() + 8 : 8`
// ternaries summed with sizeof(C3DMeshLODInfo) into one `lea eax,[eax+edi+34h]`; the list pointer is a named
// local (kept in edi for both calls).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a24870 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ConvertToMeshStats@C3DMeshLODInfo@@AAEXXZ
// Flags: /O2 /Oy /W3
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

void C3DMeshLODInfo::ConvertToMeshStats()
{
    LOD = 4;
    Mesh->ConvertToMeshStats();
    RemoveFromResourceList();
    SetResourceSize(Sizeof());
    CResourceList& list = MeshInfo->Bank->MeshStatsResourceBank.GetResourceList();
    list.AddResource(*this);
    list.MakeFreeSpace(0);
}
