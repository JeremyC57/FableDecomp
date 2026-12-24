// C3DMeshLODInfo::OnResourceLoaded() -- with file data present, build the mesh; when that fails remove this LOD from the owning mesh info
// Leaf: ?OnResourceLoaded@C3DMeshLODInfo@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A25470, length 48 bytes.
// Identity: slot 5 of C3DMeshLODInfo's vftable 0x0129CDA4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: 0x00A24520 C3DMeshLODInfo::BuildMesh(bool, bool), 0x00A249A0 C3DMeshInfo::RemoveLOD(unsigned long, bool) const
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_CMESHDATABANK_STATS_LOADING_PASS33
class C3DMeshInfo { public:
private:
    void RemoveLOD(unsigned long lod, bool keepStats) const;   // 0x00A249A0 ?RemoveLOD@C3DMeshInfo@@ABEXK_N@Z (private; the LOD info is its friend)
    friend class C3DMeshLODInfo;
public:
};
#include "engine/C3DMeshLODInfo.h"
void C3DMeshLODInfo::OnResourceLoaded()
{
    if (!FileData.IsNull()) {
        if (!BuildMesh(true, false))
            MeshInfo->RemoveLOD(LOD, false);
    }
}
