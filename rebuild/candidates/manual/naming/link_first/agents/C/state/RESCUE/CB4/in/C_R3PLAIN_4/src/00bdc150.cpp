// Leaf: ?IsBackgroundAtFullDetailInArea@CEngineLandscapeMap@@QBE_NJJJJ@Z
// CEngineLandscapeMap::IsBackgroundAtFullDetailInArea(long,long,long,long)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDC150, oracle length 17 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov ecx,[ecx+4] ; test ecx,ecx ; jne L ; mov al,1 ; ret 10h ; L: jmp CLandscapeBackgroundTreeNode::IsBackgroundAtFullDetailInArea
// PDB: CEngineLandscapeMap +0x04 = CLandscapeBackgroundTreeNode* PatchTree. With no background
// patch tree loaded every area counts as "full detail" (true); otherwise the query is forwarded
// to the tree root (0x00BF6D50, same four long arguments), which VC7.1 emits as a tail jump.

#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_ISATFULLDETAIL
#include "engine/CLandscapeBackgroundTreeNode.h"

class CEngineLandscapeMap { public:
    void*                              __vftable;   // +0x00
    CLandscapeBackgroundTreeNode* PatchTree;   // +0x04 (PDB: CLandscapeBackgroundTreeNode*)
    bool IsBackgroundAtFullDetailInArea(long minX, long minY, long maxX, long maxY) const;
};

bool CEngineLandscapeMap::IsBackgroundAtFullDetailInArea(long minX, long minY, long maxX, long maxY) const
{
    CLandscapeBackgroundTreeNode* tree = this->PatchTree;
    if (!tree)
        return true;                    // nothing to stream in: always at full detail
    return tree->IsBackgroundAtFullDetailInArea(minX, minY, maxX, maxY);
}
