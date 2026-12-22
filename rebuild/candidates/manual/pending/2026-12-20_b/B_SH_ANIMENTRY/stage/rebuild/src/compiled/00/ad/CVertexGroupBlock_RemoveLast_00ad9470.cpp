// CVertexGroupBlock::RemoveLast(unsigned long count) -- pop the last `count` entries of the pointer vector, erasing each one's key range from the owning tree before the pop
// Leaf: ?RemoveLast@CVertexGroupBlock@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD9470, length 84 bytes.
// Callees: the tree's equal_range(const key&) @ 0x005D8676 (hidden-pointer pair<iterator, iterator> result,
// lower bound @ 0x005D8446 and upper bound @ 0x005D84F2 inside; manifest "CompareDataOffset::operator()" is
// propagated), erase(iterator first, iterator last) @ 0x005D8561 (manifest "CTCCarryable_RemoveAndDestroy",
// propagated) with each 4-byte iterator passed BY VALUE through a user copy constructor (built in the slot:
// `push ecx ; mov eax,esp ; mov [eax],value`).
// Shape: `count` in ebx with the unsigned entry test (`test ebx,ebx ; jbe`), the tree's address in edi, the
// 8-byte frame holding the pair, the key = `m_pLast - 1` (a POINTER value, the element address, pushed by
// value; a const-reference key would be copied into the frame first), the pair words re-read from the frame for the two
// by-value iterators (second then first), then `--m_pLast` as load/add -4/store, `dec ebx ; jne`.
// Layout: the vector's `last` at +4 (4-byte elements), the tree (VC6-era _Tree: head pointer) at +0xc.
// B_SH_ANIMENTRY (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x005D8676 is called under the home row's own name.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_REMOVELAST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_EQUAL_RANGE_CALLED
#define FABLE_RETAIL_STLP_MAP_RANGE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#include "fable_compiler.h"
#include "engine/CVertexGroupBlock.h"

void CVertexGroupBlock::RemoveLast(unsigned long count)
{
    while (count > 0) {
        std::pair<std::map<unsigned long, long>::iterator, std::map<unsigned long, long>::iterator> range = GroupToIndexMap.equal_range(Groups.back());
        GroupToIndexMap.erase(range.first, range.second);
        Groups.pop_back();
        --count;
    }
}
#pragma optimize("s", on)
