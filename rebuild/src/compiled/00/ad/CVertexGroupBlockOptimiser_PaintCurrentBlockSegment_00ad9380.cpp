// Leaf: ?PaintCurrentBlockSegment@CVertexGroupBlockOptimiser@@AAEXK@Z
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_INTERSECTION
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CARRAY
#include "engine/CVertexGroupBlockOptimiser.h"

void CVertexGroupBlockOptimiser::PaintCurrentBlockSegment(unsigned long index)
{
    CurrentBlockSegmentIndices[index] = CurrentBlockSegmentCount;
    CVertexGroupBlock& segment = CurrentBlockSegmentGroups.back();
    segment.AddGroupsFrom(InputList[index]);
    for (unsigned long i = 0; i < CurrentBlockSegmentIndices.size(); ++i) {
        if (RemainingBlocks[i] && CurrentBlockSegmentIndices[i] == -1 && segment.SharesGroupWith(InputList[i]))
            PaintCurrentBlockSegment(i);
    }
}