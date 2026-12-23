// CEngineInternalPrimitiveAnimatedMesh::GetBoneScalings(C3DMesh2* mesh) -- the cached per-bone scaling array for `mesh` (initialised on the first request), or null while the primitive has no animated skeleton
// Leaf: ?GetBoneScalings@CEngineInternalPrimitiveAnimatedMesh@@QAEPAVC3DVector@@PAVC3DMesh2@@@Z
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
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT_NOINLINE   // only for its FABLE_STLP_NOINLINE definition
#define FABLE_RETAIL_STLP_TREE_ASTAR_FIND_CALL_PASS23   // the tree find 0x00B83520 stays a call, its body visible
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

class C3DMesh2 { public:
    unsigned char _pad[0xe8];
    unsigned long m_meshID;                        // +0xe8 (the bone-scaling cache key)
};

typedef std::map<unsigned long, CArray<C3DVector> > CBoneScalingMap;   // Ego_r.pdb CCache::BoneScalings

struct SAnimationState {
    unsigned char _pad[0x18];
    void*         m_pSkeleton;                     // +0x18
};

class CEngineInternalPrimitiveAnimatedMesh {
public:
    virtual void v000();
    unsigned char    _pad04[0x74];
    SAnimationState* m_pAnimationState;            // +0x78 (inside the PDB C3DAnimationInterpolator Anim at +0x70)
    unsigned char    _pad7c[0x58];
    CBoneScalingMap  Cache;                        // +0xd4
    void InitialiseBoneScalings(const C3DMesh2& mesh) const;   // 0x00BD2A90 (Ego_r + FableWin QBE ... ABV)
    C3DVector* GetBoneScalings(C3DMesh2* mesh);
};

static inline C3DVector* GetData(CArray<C3DVector>& scalings)
{
    return (long)scalings.size() ? scalings.begin() : (C3DVector*)&scalings;
}

C3DVector* CEngineInternalPrimitiveAnimatedMesh::GetBoneScalings(C3DMesh2* mesh)
{
    if (m_pAnimationState == 0 || m_pAnimationState->m_pSkeleton == 0)
        return 0;
    unsigned long key = mesh->m_meshID;
    CBoneScalingMap::iterator it = Cache.find(key);
    if (it == Cache.end()) {
        InitialiseBoneScalings(*mesh);
        key = mesh->m_meshID;
        it = Cache.find(key);
    }
    return GetData((*it).second);
}
