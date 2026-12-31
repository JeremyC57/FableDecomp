// CLandscapeBackgroundTreeNode::FreeableResourceFreeBlock() -- landscape memory pressure hook: drop this node's sub node (and its pending load task) unless the map is locked, the node is visible, still at the top band or needed for the camera range
// Grade: RELOCATION_MATCH -- the five early-out tests are five separate `if (x) return false;` statements: VC7.1 then places their shared false exit inline right after the chain (before `push edi`) like retail; the single `||` test moved it to the end of the body
// Leaf: ?FreeableResourceFreeBlock@CLandscapeBackgroundTreeNode@@EAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF7F70, length 177 bytes (`ret`, private virtual returning bool).
// Callees: CLandscapeBackgroundTreeNode::GetPatch @ 0x00BF6130, GetSplitBranch @ 0x00BF6160 (result unused), GetDesiredLODBand
// @ 0x00BF7DF0 (it returns a long compared with 1), the sub node's virtual deleting
// destructor (slot 0), CLandscapeBackgroundLoadTask's scalar deleting destructor @ 0x00BF8C10.
// Layout: engine/CLandscapeBackgroundTreeNode.h (LODLoadInfo +0x0C, AsyncLoadTask +0x98, SubNode +0xA0, Map +0xA4) and
// CEngineLandscapeMap::MemoryFreeingLocked at +0x5C. The function is private and virtual there, as in all three PDBs. The header's inline
// GetPatch and GetSplitBranch stay calls here, as in Fable.exe (0x00BF6130, 0x00BF6160).
// Shape: the load task is the landed 0x00BF8C10 model (inline dtor plus inline class operator delete: VC7.1 then calls the
// out-of-line ??_G with 1). `delete SubNode; SubNode = 0;` (clear after the join) versus
// `if (AsyncLoadTask) { delete AsyncLoadTask; AsyncLoadTask = 0; }` (clear inside the branch).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_GETEDGESTRIP
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_UPDATEBACKGROUNDLOD
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_STATICLOD
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_VIRTUALS
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST
enum LS_LOADING_STATUS { LS_LOADING_STATUS_SUCCESS = 1, LS_LOADING_STATUS_LOADING = 2, LS_LOADING_STATUS_FAILED = 3 };
#include "engine/CLandscapeBackgroundTreeNode.h"
#include "engine/CEngineStaticMapFileBlockManager.h"
#include "engine/CLandscapeBackgroundLoadTask.h"

bool CLandscapeBackgroundTreeNode::FreeableResourceFreeBlock()
{
    if (Map->MemoryFreeingLocked)
        return false;
    if (!SubNode)
        return false;
    if (VisibleLastFrame)
        return false;
    if (!VisibleLastFrameHasBeenUpdated)
        return false;
    if (FirstNonSplitBand == 8)
        return false;
    CLandscapeBackgroundPatch* patch = GetPatch();
    GetSplitBranch();
    if (GetDesiredLODBand() == 1)
        return false;
    if (patch && patch->LODBand >= LODLoadInfo[LastBand].OptimizedBandRemap)
        return false;
    delete SubNode;
    SubNode = 0;
    if (AsyncLoadTask) {
        delete AsyncLoadTask;
        AsyncLoadTask = 0;
    }
    return true;
}
