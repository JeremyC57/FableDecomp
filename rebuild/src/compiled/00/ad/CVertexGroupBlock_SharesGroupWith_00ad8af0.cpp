// Leaf: ?SharesGroupWith@CVertexGroupBlock@@QBE_NABV1@@Z
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_INTERSECTION
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#include "engine/CVertexGroupBlock.h"
typedef std::map<unsigned long, long> CGroupMap;
bool CVertexGroupBlock::SharesGroupWith(const CVertexGroupBlock& other) const
{
    CGroupMap::const_iterator left = GroupToIndexMap.begin();
    CGroupMap::const_iterator right = other.GroupToIndexMap.begin();
    CGroupMap::const_iterator leftEnd = GroupToIndexMap.end();
    CGroupMap::const_iterator rightEnd = other.GroupToIndexMap.end();
    bool shares = false;
    while (left != leftEnd && right != rightEnd) {
        if (left->first < right->first)
            ++left;
        else if (right->first < left->first)
            ++right;
        else {
            shares = true;
            break;
        }
    }
    return shares;
}
