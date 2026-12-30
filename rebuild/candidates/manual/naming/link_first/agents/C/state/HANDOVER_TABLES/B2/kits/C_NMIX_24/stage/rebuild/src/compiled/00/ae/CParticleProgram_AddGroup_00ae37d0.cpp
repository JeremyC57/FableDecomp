// CParticleProgram::AddGroup(const C3DGroup2& group) -- add a mesh group to the program: append an empty group to both the simulated and the non-simulated group arrays, give both the source group's bone, then re-index every vertex blend of the source through the particle and vertex remap tables (entries of -1 are dropped)
// Leaf: ?AddGroup@CParticleProgram@@QAEXABVC3DGroup2@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE37D0, length 332 bytes (+ int3 padding), `ret 4`, 8-aligned frame.
// Identity: Ego_r.pdb ?AddGroup@CParticleProgram@@QAEXABVC3DGroup2@@@Z.
// Callees: C3DGroup2::C3DGroup2() 0x00AC40C0, std::vector<C3DGroup2>::push_back 0x00AE83D0, free 0x00BFEA14 (the temporary's
// blend array), C3DGroup2::SetBoneIndex 0x00AC4070, C3DGroup2::AddVertexBlend 0x00AC4110 (manifest labels propagated).
// Layout: Ego_r.pdb CParticleProgram with the retail CArray 12 bytes (PDB 16): ParticleIndices +0xDC, VertexIndices
// +0xE8, SimGroups +0xFC, NonSimGroups +0x108; C3DGroup2 (16 bytes retail): BoneIndex +0, VertexBlends +4;
// C3DVertexBlend2 {VertexIndex, BlendValue}.
// Shape: the empty group pushed is an argument temporary (its blend storage freed inline); both back() references
// are taken before the bone stores; the source blend is read through a reference into two named locals (the dead
// `lea` of the element stays) and each re-indexed blend is a by-value temporary in the 8-aligned frame.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_COPY_TO_PASS30
#define FABLE_RETAIL_C3DVERTEXBLEND2_GETTERS
#define FABLE_RETAIL_C3DGROUP2
#define FABLE_RETAIL_C3DGROUP2_ADDVERTEXBLEND
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLEPROGRAM_READ_PASS24
#define FABLE_RETAIL_CPARTICLEPROGRAM_PASS22_CLEARGROUPS
#define FABLE_RETAIL_CPARTICLEPROGRAM_ADDGROUP
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDataInputStream.h"
#include "engine/C3DGroup2.h"
namespace std { template<> void vector<C3DGroup2>::push_back(const C3DGroup2& x); }   // 0x00AE83D0
#include "engine/CParticleProgram.h"

void CParticleProgram::AddGroup(const C3DGroup2& group)
{
    SimGroups.push_back(C3DGroup2());
    NonSimGroups.push_back(C3DGroup2());
    C3DGroup2& sim = SimGroups.back();
    C3DGroup2& nonSim = NonSimGroups.back();
    sim.SetBoneIndex(group.GetBoneIndex());
    nonSim.SetBoneIndex(group.GetBoneIndex());
    for (unsigned long i = 0; i < group.GetVertexBlendCount(); ++i) {
        const C3DVertexBlend2& blend = group.PeekVertexBlend(i);
        unsigned long vertex = blend.GetVertexIndex();
        float value = blend.GetBlendValue();
        if (vertex < ParticleIndices.size() && ParticleIndices[vertex] != -1)
            sim.AddVertexBlend(C3DVertexBlend2(ParticleIndices[vertex], value));
        if (vertex < VertexIndices.size() && VertexIndices[vertex] != -1)
            nonSim.AddVertexBlend(C3DVertexBlend2(VertexIndices[vertex], value));
    }
}
