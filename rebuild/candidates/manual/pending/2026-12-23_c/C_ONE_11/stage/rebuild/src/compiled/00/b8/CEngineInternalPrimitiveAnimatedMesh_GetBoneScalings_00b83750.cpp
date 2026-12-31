// CEngineInternalPrimitiveAnimatedMesh::GetBoneScalings(C3DMesh2* mesh) -- the cached per-bone scaling array for `mesh` (initialised on the first request), or null while the primitive has no animated skeleton
// Leaf: ?GetBoneScalings@CEngineInternalPrimitiveAnimatedMesh@@QBEPBVC3DVector@@ABVC3DMesh2@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Grade: RELOCATION_MATCH (retry helper C) -- STLport layering: the inline map::find forwards to the out-of-line _Rb_tree::find 0x00B83520, given its same-TU noinline body (landed 0x006699C0 shape). Both results then land in the iterator's one frame word and are re-read from it, as retail (was DIFFER(167v155)). The Tried/Next notes below are from the earlier extern-callee attempts.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B83750, length 155 bytes (`ret 4`).
// Callees: the cache map's find(const unsigned long&) @ 0x00B83520 (thiscall on +0xD4, iterator by hidden pointer; manifest
// "RBTree_LowerBound"), InitialiseBoneScalings(C3DMesh2*) @ 0x00BD2A90.
// Layout: the animation state pointer +0x78 (inside the PDB C3DAnimationInterpolator Anim at +0x70; +0x18 tested non-null), the
// CCache map at +0xD4 (header node pointer first; node key +0x10, value vector<C3DVector> +0x14); the key is the mesh's +0xE8 word,
// copied into the dead `mesh` argument slot for the by-reference find. Return: `size() ? start : (C3DVector*)&vector` (signed /12).
// Tried: (a) key local + reassigned iterator [this file]; (b) two scoped lookups with two returns (no tail merge, 194 bytes);
// (c) user copy/assignment on the iterator (same as a); (d) a long key converted at the call (same temporaries).
// Next: lane gap candidate (RTM coalescing of the call-result temporary with the dead iterator); try a `CBoneScalingArray*` result
// helper or a `goto`-shaped single lookup if Fable 5.1 has another idea.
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
#define FABLE_RETAIL_C3DBONE2_GETNAMECRC
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_GETBONETRANSFORMATIONS
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT_NOINLINE   // only for its FABLE_STLP_NOINLINE definition
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE   // the tree find 0x00B83520 stays a call, its body visible
class CMatrix4x4;
#include "rebuild_abi.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/C3DBone2.h"
#include "engine/C3DMesh2.h"

static inline const C3DVector* GetData(const CArray<C3DVector>& scalings)
{
    return (long)scalings.size() ? scalings.begin() : (const C3DVector*)&scalings;
}

const C3DVector* CEngineInternalPrimitiveAnimatedMesh::GetBoneScalings(const C3DMesh2& mesh) const
{
    if (Anim.StartState.HasSkeletalMorph()) {
        unsigned long meshID = mesh.GetMeshID();
        std::map<unsigned long, CArray<C3DVector> >::iterator it = Cache.BoneScalings.find(meshID);
        if (it == Cache.BoneScalings.end()) {
            InitialiseBoneScalings(mesh);
            meshID = mesh.GetMeshID();
            it = Cache.BoneScalings.find(meshID);
        }
        return GetData((*it).second);
    }
    return 0;
}
