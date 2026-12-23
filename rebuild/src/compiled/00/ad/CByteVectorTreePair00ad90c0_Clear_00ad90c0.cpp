// CVertexGroupBlock::Clear() -- empty the group list (the inlined vector erase whose copy is a zero-length memmove) and the group-to-index map
// Leaf: ?Clear@CVertexGroupBlock@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD90C0, length 83 bytes (+ int3 padding).
// Name: Ego_r.pdb; layout Groups +0, GroupToIndexMap +0xC as in the landed destructor 0x00A96DA0 (was a model named by its address).
// Callees: memmove 0x00BFEAE6 and the tree's recursive _M_erase 0x004507A1.
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#define FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_DTOR_INLINE
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_CLEAR_DECL
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexGroupBlock.h"

void CVertexGroupBlock::Clear()
{
    Groups.clear();
    GroupToIndexMap.clear();
}
