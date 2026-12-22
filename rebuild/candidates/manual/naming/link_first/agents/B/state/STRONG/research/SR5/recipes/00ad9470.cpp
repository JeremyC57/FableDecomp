// Leaf: ?RemoveLast@CVertexGroupBlock@@QAEXK@Z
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
