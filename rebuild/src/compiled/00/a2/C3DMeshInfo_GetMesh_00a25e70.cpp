// C3DMeshInfo::GetMesh(CCountedPointer<const C3DMesh2>&, unsigned long lod, unsigned long flags) const -- hand out the mesh of the requested LOD (clamped and walked down to one with data), touching it; otherwise start loading it (unless flag 4), optionally wait for it (flag 0x10 + 1|2), fall back to any lower then higher LOD that already has a mesh, or (flag 1 without 4) block on the load and build it
// Name (NF143, q4942 / q4943): ListRemove 0x009FBFB0 / ListInsert 0x009FBF90 are private CResource members in Ego_r.pdb / FableWin.pdb
//   (?ListRemove@CResource@@AAEXXZ / ?ListInsert@CResource@@AAEXPAV1@0@Z); the row's local CResource declares them private and the
//   touch (FableWin.pdb's inline CResource::TouchResource body) is a public inline CResource member, the 0x00A262B0 form (was public
//   QAE declarations and a Touch on the derived class).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A25E70, length 755 bytes (`ret 0Ch`, returns bool).
// Callees: BeginLoading 0x00A256F0 (urgent = flag 0x20), CCountedPointer<const C3DMesh2>::operator= 0x00A2ACC0 (byte-identical
//   COMDAT, manifest "CCountedPointer<CDiskFileWin32>::operator="), CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   DisplayProgress 0x009E9F40, CBankFileAsyncData::WaitUntilFinished 0x009D5B60, CResource::AddToResourceList 0x009FC440
//   (manifest "CTCActivationTrigger::OnKill" is propagated), C3DMeshLODInfo::BuildMesh(bool, bool) 0x00A24520,
//   CResource::SetAsUnloadable 0x009FBF50, ListRemove 0x009FBFB0 / ListInsert 0x009FBF90, operator delete 0x00BFE9BC.
// Shape: the sibling of the landed GetMeshStats 0x00A25530 (same local model). GetLODInfo is the inline
//   `MeshData ? LODMeshes[lod] : 0`; the upward walk tests the inline IsLODPresent(i) predicate (unrotated). Retail
//   calls the counted-pointer assignment out of line at four sites and inlines it (Info read first) only at the final
//   blocking-load site, so the type is modelled non-template with a same-TU auto_inline(off) operator= stand-in and an
//   inline Assign for the last site (letting VC choose inlined the last two sites).
// Layout: engine/C3DMeshInfo.h MeshData +0xc, LODDataSizes[4] +0x50; C3DMeshLODInfo Mesh +0x1c, FileData +0x24 (as
//   GetMeshStats, modelled locally for the polymorphic CResource base).
// Name fix (agentNF6 2026-11-10): CResource::RemoveFromResourceList 0x009FC440 (?RemoveFromResourceList@CResource@@QAEXXZ, Ego_r.pdb / FableWin.pdb; body: if the resource is in a list (+8), the list unlinks it, call 0x009FC020).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a25e70 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetMesh@C3DMeshInfo@@QBE_NAAV?$CCountedPointer@$$CBVC3DMesh2@@@@KK@Z
// Flags: /O2 /Oy /W3 /d2inlT65
// Inline-budget: four calls to 00A2ACC0. Only the final assignment expands.
// The default expands the fourth too (797 bytes). T60 gives 771 bytes.
// FableWin GetLODInfo 0313D300 and SetAsUnloadable 03176EC0. The cross-type
// assignment is the same template instantiation as 00A2ACC0.
#define FABLE_RETAIL_MESH_LOD_ACCESS_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WAITUNTILFINISHED
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_C3DMESHINFO_ISLOADED
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/CResourceList.h"
#include "engine/C3DMeshLODInfo.h"
#include "engine/C3DMeshInfo.h"

namespace NProgressDisplay { void FABLE_FASTCALL DisplayProgress(const CCharString& text, float progress, bool a, bool b); }

inline C3DMeshLODInfo* C3DMeshInfo::GetLODInfo(unsigned long lod) const
{
    if (MeshData.Get())
        return MeshData->LODMeshes[lod].Get();
    return 0;
}

bool C3DMeshInfo::GetMesh(CCountedPointer<const C3DMesh2>& out, unsigned long lod, unsigned long flags) const
{
    if (lod > 3)
        lod = 3;
    while (LODDataSizes[lod] == 0)
        --lod;
    C3DMeshLODInfo* info = GetLODInfo(lod);
    if (info) {
        info->TouchResource();
        if (info->Mesh.Data) {
            out = info->Mesh;
            return true;
        }
    }
    if (!(flags & 4)) {
        BeginLoading(lod, true, ((flags >> 5) & 1) != 0);
        info = GetLODInfo(lod);
        if (flags & 0x10) {
            if (flags & 3) {
                NProgressDisplay::DisplayProgress("Asset Wait: Mesh 1", -1.0f, false, false);
                if (info->FileData->WaitUntilFinished()) {
                    info->RemoveFromResourceList();
                    info->BuildMesh(true, false);
                }
                if (info->Mesh.Data) {
                    out = info->Mesh;
                    return true;
                }
            }
            return false;
        }
    }
    if (MeshData.Get()) {
        for (long i = lod - 1; i >= 0; --i) {
            C3DMeshLODInfo* lower = MeshData->LODMeshes[i].Get();
            if (lower && lower->Mesh.Data) {
                lower->TouchResource();
                if (lower->Mesh.Data) {
                    out = lower->Mesh;
                    return true;
                }
                return false;
            }
        }
        for (unsigned long j = lod + 1; HasLOD(j); ++j) {
            C3DMeshLODInfo* upper = MeshData->LODMeshes[j].Get();
            if (upper && upper->Mesh.Data) {
                upper->TouchResource();
                if (upper->Mesh.Data) {
                    out = upper->Mesh;
                    return true;
                }
                return false;
            }
        }
    }
    if ((flags & 5) == 1) {
        NProgressDisplay::DisplayProgress("Asset Wait: Mesh 2", -1.0f, false, false);
        info->FileData->WaitUntilFinished();
        info->RemoveFromResourceList();
        info->BuildMesh(true, ((flags >> 6) & 1) != 0);
        if (flags & 8)
            info->SetAsUnloadable();
        if (info->Mesh.Data) {
            out = info->Mesh;
            return true;
        }
    }
    return false;
}

