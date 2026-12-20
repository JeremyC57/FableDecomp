// 00bf6160 CLandscapeBackgroundTreeNode::GetSplitBranch
// Leaf: ?GetSplitBranch@CLandscapeBackgroundTreeNode@@QAEPAVCLandscapeBackgroundSubNodeSplitBranch@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF6160; Ego_r.pdb ?GetSplitBranch@CLandscapeBackgroundTreeNode@@QAEPAVCLandscapeBackgroundSubNodeSplitBranch@@XZ.
// The sub-node (+0xA0) when it is not a patch (its IsPatch virtual, slot 4), else 0: the header's inline (engine/CLandscapeBackgroundTreeNode.h,
// FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_GETEDGESTRIP), which the landscape rows emit as pick-any copies; this row emits retail's
// out-of-line copy through the scaffolding helper (rule-3 home change form (b)).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_GETEDGESTRIP
#include "engine/CLandscapeBackgroundTreeNode.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member as this row's COMDAT; the address-of form of the rule-3 home change)
typedef CLandscapeBackgroundSubNodeSplitBranch* (CLandscapeBackgroundTreeNode::*GetSplitBranchPtr)();
template<GetSplitBranchPtr F> struct CAddressOfGetSplitBranch { static GetSplitBranchPtr Get() { return F; } };
template struct CAddressOfGetSplitBranch<&CLandscapeBackgroundTreeNode::GetSplitBranch>;
}
