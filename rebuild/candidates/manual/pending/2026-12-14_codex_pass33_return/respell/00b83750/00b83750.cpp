// Leaf: ?GetBoneScalings@CEngineInternalPrimitiveAnimatedMesh@@QBEPBVC3DVector@@ABVC3DMesh2@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_GETBONETRANSFORMATIONS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_GETANIMATIONMANAGER
#define FABLE_RETAIL_C3DMESHINFO_GETMESHSTATS
#define FABLE_RETAIL_C3DMESHINFO_LOADSTATS
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SKELETALMORPH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_BONESCALINGS
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DMESH2_BONES
#define FABLE_RETAIL_STLP_MAP
// C3DBone2 (Ego_r.pdb, 60 bytes; no shared header): defined before C3DMesh2.h, whose inline GetBone indexes it.
class C3DBone2 {
public:
    unsigned long GetNameCRC() const { return NameCRC; }                // Ego_r ?GetNameCRC@C3DBone2@@QBEKXZ (inline)
    unsigned long NameCRC;                                               // +0x00
    long Parent;                                                         // +0x04
    long OriginalNoChildren;                                             // +0x08
    unsigned char LocalizationMatrix[48];                                // +0x0C CMatrix3x4
};
#include "rebuild_abi.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/C3DMesh2.h"


const C3DVector* CEngineInternalPrimitiveAnimatedMesh::GetBoneScalings(const C3DMesh2& mesh) const
{
    if (Anim.StartState.HasSkeletalMorph()) {
        unsigned long id = mesh.GetMeshID();
        std::map<unsigned long, CArray<C3DVector> >::iterator it = Cache.BoneScalings.find(id);
        if (it == Cache.BoneScalings.end()) {
            InitialiseBoneScalings(mesh);
            id = mesh.GetMeshID();
            it = Cache.BoneScalings.find(id);
        }
        return it->second.GetAsCArray();
    }
    return 0;
}
