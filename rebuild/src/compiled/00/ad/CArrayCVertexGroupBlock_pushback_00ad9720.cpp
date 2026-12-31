// CVertexGroupBlockList::AddBlock(const CVertexGroupBlock& block) -- appends the block to Blocks (+0): STLport push_back expanded in place
// Leaf: ?AddBlock@CVertexGroupBlockList@@QAEXABVCVertexGroupBlock@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ad9720, 78 bytes, thiscall, `ret 4`.
// Identity (probable): the element copy is vector<unsigned long> + map<unsigned long, long> = Ego_r.pdb CVertexGroupBlock {CArray<unsigned long> Groups; map<unsigned long, long> GroupToIndexMap}, the overflow callee 0x00ADCE60 is bound to the CVertexGroupBlock growth insert; Ego_r.pdb defines ?push_back@?$CArray@VCVertexGroupBlock@@@@QAEXABVCVertexGroupBlock@@@Z; no caller (unreferenced). Two byte-identical CVertexGroupBlock push_backs exist (0x00AD9720, 0x00ADCFD0): one symbol each, this one the CArray member (it sits in the CVertexGroupBlockList code), the other the vector's own -- the split between the two is by position only.
// Callees: std::vector<unsigned long>::vector(const vector&) 0x00535470 (bound), std::map<unsigned long, long>::map(const map&) 0x00A96E40 (landed), vector<CVertexGroupBlock>::_M_insert_overflow 0x00ADCE60.
// Shape (family L007, representative 0x0051C800): STLport 4.6 vector::push_back verbatim, inline in the CArray member;
//   the record's implicit copy constructor copies its two members out of line (ebx = &x, then &x + member offset); the
//   empty tag of the overflow call is homed on x's argument slot.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#define FABLE_RETAIL_CVERTEXGROUPBLOCKLIST_SUBSETS
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "engine/CVertexGroupBlock.h"
#include "engine/CVertexGroupBlockOptimiser.h"

namespace {
void (CVertexGroupBlockList::*ReferenceAddBlock())(const CVertexGroupBlock&)
{
    return &CVertexGroupBlockList::AddBlock;
}
}
