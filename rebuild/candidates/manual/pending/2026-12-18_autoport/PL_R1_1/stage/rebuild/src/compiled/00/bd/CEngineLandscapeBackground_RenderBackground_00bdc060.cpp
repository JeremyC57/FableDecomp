// Leaf: ?RenderBackground@CEngineLandscapeMap@@QAEXXZ
// Retail 0x00BDC060. Null-guarded forward to
// CLandscapeBackgroundTreeNode::Render (0x00BF71D0). Kept as `call; ret` rather
// than tail-called because the forwarder pushes an argument the callee cleans.
#define FABLE_RETAIL_CENGINELANDSCAPEMAP_SELFROWS_PL_R1_1
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CEngineLandscapeMap.h"
class CLandscapeBackgroundTreeNode { public:
public:
    void Render(unsigned long);   // 0x00BF71D0
};

void CEngineLandscapeMap::RenderBackground()
{
    if (PatchTree != 0) {
        PatchTree->Render(0);
    }
}
