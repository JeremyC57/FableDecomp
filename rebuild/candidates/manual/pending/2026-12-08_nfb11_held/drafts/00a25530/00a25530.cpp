// C3DMeshInfo::GetMeshStats() -- the mesh's stats: from the stats LOD or any loaded LOD that already has a mesh, else load the stats synchronously (with an "Asset Wait" progress line) and build them
// Name (NF143, q4942 / q4943): ListRemove 0x009FBFB0 / ListInsert 0x009FBF90 are private CResource members in Ego_r.pdb / FableWin.pdb
//   (?ListRemove@CResource@@AAEXXZ / ?ListInsert@CResource@@AAEXPAV1@0@Z); the row's local CResource declares them private and the
//   touch (FableWin.pdb's inline CResource::TouchResource body) is a public inline CResource member, the 0x00A262B0 form (was public
//   QAE declarations and a Touch on the derived class).
// Leaf: GetMeshStats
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
#include "fable_compiler.h"
class CCharStringData;
class CCharString { public:
    CCharStringData* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
#include "engine/NProgressDisplay.h"   // NProgressDisplay::DisplayProgress(text, progress, flag1, flag2) 0x009E9F40 (Ego_r + FableWin; NFB11 b12b13b: was a global stand-in with the parameters reordered; under __fastcall text ecx, flag1 dl, progress and flag2 on the stack in both, acctB_b12b13)

class CResourceList;
class CResource { public:
    virtual void Destroy(int flags);
    virtual void Delete();                 // slot 1 (+4)
    virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void Build();                  // slot 5 (+0x14)
    unsigned long IVRefCount;              // +4
    CResourceList* ResourceList;           // +8
    CResource* PrevResource;               // +0xc
    CResource* NextResource;               // +0x10
    unsigned long ResourceSize;            // +0x14
    unsigned long LastUsedFrame;           // +0x18
private:
    void ListRemove();                     // 0x009FBFB0
    void ListInsert(CResource* prev, CResource* next);   // 0x009FBF90
public:
    void Touch();
    void SetAsUnloadable();                // 0x009FBF50
    void RemoveFromResourceList();              // 0x009FC440
};
class CResourceList { public:
    long m_pad0;
    CResource Head;                        // +4
    unsigned long ResourceCount;           // +0x20
    long AllocatedMemory;                  // +0x24
    long MaximumMemory;                    // +0x28
    unsigned long CurrentFrame;            // +0x2c
};
FABLE_FORCEINLINE void CResource::Touch()
{
    if (ResourceList && LastUsedFrame != ResourceList->CurrentFrame) {
        ListRemove();
        ListInsert(ResourceList->Head.PrevResource, &ResourceList->Head);
        LastUsedFrame = ResourceList->CurrentFrame;
    }
}

#include "engine/CCountedPointer.h"

class CBankFileAsyncData { public: bool WaitUntilFinished(); };   // 0x009D5B60
class C3DMeshStats { public:};
class C3DMesh2 : public C3DMeshStats { public:};

class C3DMeshLODInfo : public CResource { public:
    CCountedPointer<C3DMesh2> Mesh;        // +0x1c
    CBankFileAsyncData* FileData;          // +0x24 CCountedPointer<CBankFileAsyncData>::Data
    void* FileDataInfo;                    // +0x28
    void* MeshInfo;                        // +0x2c
    unsigned char LOD;                     // +0x30
    bool UsedMeshStats;                    // +0x31
};
struct CMeshData {
    virtual void Destroy(int flags);
    unsigned long IVRefCount;              // +4
    C3DMeshLODInfo* LODMeshes[4];          // +8 CIVCountedPointer<C3DMeshLODInfo>
    C3DMeshLODInfo* MeshStats;             // +0x18
};

class C3DMeshInfo {
public:
    virtual void v00();
    long m_04, m_08;
    CMeshData* MeshData;                   // +0xc CIVCountedPointer<CMeshData>
    unsigned char _10[0x40];
    unsigned long LODDataSizes[4];         // +0x50
    void BeginLoadingStats(bool wait);     // 0x00A24A80
    bool IsLODPresent(unsigned long lod) const { return lod < 4 && LODDataSizes[lod] != 0; }
    long FindLoadedLOD() const
    {
        if (MeshData) {
            for (unsigned long i = 0; IsLODPresent(i); ++i)
                if (MeshData->LODMeshes[i])
                    return i;
        }
        return -1;
    }
    CCountedPointer<const C3DMeshStats> GetMeshStats();
};

CCountedPointer<const C3DMeshStats> C3DMeshInfo::GetMeshStats()
{
    bool load = true;
    if (MeshData) {
        C3DMeshLODInfo* stats = MeshData->MeshStats;
        if (stats) {
            if (stats->Mesh.Data) {
                stats->Touch();
                return stats->Mesh;
            }
            load = false;
        }
        for (unsigned long i = 0; IsLODPresent(i); ++i) {
            C3DMeshLODInfo* lod = MeshData->LODMeshes[i];
            if (lod) {
                if (lod->Mesh.Data) {
                    lod->Touch();
                    lod->UsedMeshStats = true;
                    return lod->Mesh;
                }
                load = false;
            }
        }
    }
    if (load)
        BeginLoadingStats(true);
    C3DMeshLODInfo* info = MeshData->MeshStats;
    if (!info)
        info = MeshData->LODMeshes[FindLoadedLOD()];
    NProgressDisplay::DisplayProgress("Asset Wait: Mesh Stats", -1.0f, false, false);
    info->FileData->WaitUntilFinished();
    info->RemoveFromResourceList();
    ++info->IVRefCount;
    info->Build();
    if (--info->IVRefCount == 0) {
        info->Delete();
        BeginLoadingStats(true);
        info = MeshData->MeshStats;
        info->FileData->WaitUntilFinished();
        info->RemoveFromResourceList();
        info->Build();
    }
    info->SetAsUnloadable();
    info->UsedMeshStats = true;
    return info->Mesh;
}