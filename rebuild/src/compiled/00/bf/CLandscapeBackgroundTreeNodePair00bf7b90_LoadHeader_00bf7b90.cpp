// CLandscapeBackgroundSubNodeSplitBranch::Load(CMemoryDataInputStream& stream) -- loads the headers of the split branch's two tree nodes
// (GetBranch(0) = LeftBranch +0x04, GetBranch(1) = RightBranch +0xEC) from the same stream
// Leaf: ?Load@CLandscapeBackgroundSubNodeSplitBranch@@QAEXAAVCMemoryDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF7B90, 34 bytes (`ret 4`).
// Names: self Ego_r.pdb 00a3f490 / FableWin.pdb 02de6c20; parameter `stream` from FableWin.pdb. Callers 0x00BF8398 (in ProcessBackgroundLoading
//   0x00BF8030) and 0x00BF8731 (in ProcessLoadTask 0x00BF84C0); FableWin's ProcessBackgroundLoading / ProcessLoadTask call ?Load@ here too.
// FIX3 r4 (2026-12-10): re-authored and renamed from the landed CLandscapeBackgroundTreeNodePair_00bf7b90::LoadHeader(CDataInputStream*) (a
//   made-up pair class with the callee's pointer spelling ?LoadHeader@CLandscapeBackgroundTreeNode@@QAEXPAVCDataInputStream@@@Z) on the shared
//   engine/CLandscapeBackgroundSubNodeSplitBranch.h (new LOAD opt-in: Load + the inline GetBranch of FableWin 02cfddf0) and
//   engine/CLandscapeBackgroundTreeNode.h. FableWin body 02de6c20: GetBranch(0).LoadHeader(stream); GetBranch(1).LoadHeader(stream).
// Callees: CLandscapeBackgroundTreeNode::LoadHeader 0x00BF7400 (?LoadHeader@CLandscapeBackgroundTreeNode@@QAEXAAVCDataInputStream@@@Z) x2.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_UPDATEBACKGROUNDLOD
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_SPLIT_BRANCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_SPLIT_BRANCH_LOAD
#include "engine/CLandscapeBackgroundSubNodeSplitBranch.h"
#include "engine/CMemoryDataInputStream.h"

void CLandscapeBackgroundSubNodeSplitBranch::Load(CMemoryDataInputStream& stream)
{
    GetBranch(0).LoadHeader(stream);
    GetBranch(1).LoadHeader(stream);
}
