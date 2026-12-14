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

void FABLE_FASTCALL DisplayProgress(const CCharString&, bool, float, bool);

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
                DisplayProgress("Asset Wait: Mesh 1", false, -1.0f, false);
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
        DisplayProgress("Asset Wait: Mesh 2", false, -1.0f, false);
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

