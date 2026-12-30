// CParticleProgram::RemapBoneIndices(std::map<unsigned long,unsigned long>& remap, CArray<C3DGroup2>& groups) -- keep only the skinning groups whose bone is in the remap table, each with its bone index rewritten through the table, and assign the survivors back to the array
// Leaf: ?RemapBoneIndices@CParticleProgram@@CIXAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@AAV?$CArray@VC3DGroup2@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE3920, 270 bytes, private static __fastcall (remap in ecx, groups in edx), `ret`.
// Identity: Ego_r.pdb and FableWin.pdb list the pair ?RemapBoneIndices@CParticleProgram@@QAEXAAV?$map@KK...@Z (the landed 0x00AE3A30,
//   which calls this row on SimGroups and NonSimGroups) and this private static `CI` overload; the registers fit (`mov ebx,edx` =
//   groups, ecx spilled = remap) and the body walks 16-byte C3DGroup2 records (BoneIndex +0, VertexBlends +4).
// Callees: vector<C3DGroup2>::reserve 0x00AE80F0, map<unsigned long,unsigned long>::operator[] 0x00553E60,
//   C3DGroup2::SetBoneIndex 0x00AC4070, vector<C3DGroup2>::push_back 0x00AE83D0, vector<C3DGroup2>::operator= 0x00AE7FE0, free
//   0x00BFEA14 (the local array's inline destructor: each group's blend block, then the group block).
// Shape: STLport 4.6 map::operator[] has its body visible (the committed FABLE_RETAIL_STLP_MAP: lower_bound + insert) though
//   VC7.1 still calls the out-of-line copy 0x00553E60; seeing that the key is only read lets c2 sink the key store [esp+18h]
//   past the tree-root load and test (0x00AE3974), as retail; with operator[] declaration-only the store precedes the header
//   load (the drafts' 4-line residue).
// Shared headers (engine/C3DGroup2.h; stlport FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE; CParticleProgram.h
//   FABLE_RETAIL_CPARTICLEPROGRAM_REMAPBONEINDICES).
#define FABLE_RETAIL_CPARTICLEPROGRAM
// CompilerFlags: /Gr
// /Gr TU: the free STLport helpers behind the copies (__uninitialized_copy 0x00AE7480 ..) are __fastcall in retail, and this row itself is static __fastcall.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
// The copies of the map<unsigned long, unsigned long> chain get the size code of their homes (0x00431363, 0x004313E9, 0x00431471, 0x004292C0, 0x004294E2) and operator[] the text of 0x00553E60:
// Inline-budget: FABLE_RETAIL_STLP_TREE_ULONG_ULONG_INSERT_SIZE_OWNER (shared header: allocate forced inline) -- without it the copies of 0x00431363, 0x004313E9 and _M_create_node 0x00431471 differ from their homes
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_INSERT_SIZE_OWNER
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CPARTICLEPROGRAM_REMAPBONEINDICES
#define FABLE_RETAIL_C3DGROUP2
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22   // _M_allocate_and_copy is protected, as in STLport and in the names of its homes
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/C3DGroup2.h"
#include "engine/CParticleProgram.h"

void __fastcall CParticleProgram::RemapBoneIndices(std::map<unsigned long, unsigned long>& remap, CArray<C3DGroup2>& groups)
{
    CArray<C3DGroup2> new_groups;
    new_groups.reserve(groups.size());
    for (unsigned long i = 0; i < groups.size(); ++i) {
        C3DGroup2& group = groups[i];
        unsigned long bone_index = group.GetBoneIndex();
        if (remap.find(bone_index) != remap.end()) {
            group.SetBoneIndex(remap[bone_index]);
            new_groups.push_back(group);
        }
    }
    groups = new_groups;
}