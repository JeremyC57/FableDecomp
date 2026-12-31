// CVertexGroupBlock::CVertexGroupBlock() -- default constructor of the 0x18-byte vertex group block: an empty group vector and an empty group -> index map
// Leaf: ??0CVertexGroupBlock@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD9030, 0x3A bytes, thiscall, returns this.
// Identity: Ego_r.pdb ??0CVertexGroupBlock@@QAE@XZ; retail layout as the landed CVertexGroupBlock::IsSubsetOf 0x00AD8C30
// (Groups CArray<unsigned long> = STLport vector +0x00, GroupToIndexMap map<unsigned long, long> +0x0C with a 0x18-byte
// node). Callers: three in the 0x00AA5xxx/0x00AA6xxx mesh code and CVertexGroupBlockOptimiser::AddBlocks 0x00AD9F10.
// Callee: malloc @ 0x00BFEA0E (the map's header node).
// The file also has CalcCurrentBlockSegments 0x00AD9B20, which expands this constructor; FableWin.pdb has both in lib_vertex_group_block.obj.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_MERASE_DECL_ONLY_ONE
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_CTORS_SIZE_ONE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_INTERSECTION
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_DTOR_INLINE
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_COUNTREMAININGGROUPS
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_ADDBLOCKS_ONE
#define FABLE_RETAIL_CVERTEXGROUPBLOCKLIST_SUBSETS
#include "engine/CVertexGroupBlockOptimiser.h"

CVertexGroupBlock::CVertexGroupBlock()
{
}

void CVertexGroupBlockOptimiser::CalcCurrentBlockSegments()
{
    CurrentBlockSegmentIndices.resize(InputList.GetBlockCount());
    CurrentBlockSegmentCount = 0;
    CurrentBlockSegmentGroups.clear();
    CurrentBlockSegmentGroups.reserve(InputList.GetBlockCount());
    for (unsigned long i = 0; i < CurrentBlockSegmentIndices.size(); ++i)
        CurrentBlockSegmentIndices[i] = -1;
    for (unsigned long i = 0; i < CurrentBlockSegmentIndices.size(); ++i) {
        if (RemainingBlocks[i] && CurrentBlockSegmentIndices[i] == -1) {
            CurrentBlockSegmentGroups.push_back(CVertexGroupBlock());
            PaintCurrentBlockSegment(i);
            ++CurrentBlockSegmentCount;
        }
    }
}
