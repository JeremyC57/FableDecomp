// CLandscapeBackgroundSubNodeSplitBranch::OnPostRelocation() -- tells both embedded tree nodes that their block has moved
// Leaf: ?OnPostRelocation@CLandscapeBackgroundSubNodeSplitBranch@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF6D10.
// Identity: slot 7 of the vftable 0x012A8258 (CLandscapeBackgroundSubNodeSplitBranch) and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CLANDSCAPEBACKGROUNDSUBNODESPLITBRANCH
#include "engine/CLandscapeBackgroundSubNodeSplitBranch.h"

// NF386 (2026-11-24): each child is a CLandscapeBackgroundTreeNode and the call is its non-virtual
// ?OnPostRelocation@CLandscapeBackgroundTreeNode@@QAEXXZ (Ego_r.pdb + FableWin.pdb; landed self 0x00BF6B70; was a made-up __fastcall HelperRelocate:
// the same `this` in ecx).
// The node class comes from the shared header (flat branch) with its additive NF386 opt-in declaring OnPostRelocation.
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_FLAT_TESSELATION_RELOCATION
#include "engine/CLandscapeBackgroundTreeNode.h"

void CLandscapeBackgroundSubNodeSplitBranch::OnPostRelocation() {
    reinterpret_cast<CLandscapeBackgroundTreeNode*>(LeftBranch)->OnPostRelocation();
    reinterpret_cast<CLandscapeBackgroundTreeNode*>(RightBranch)->OnPostRelocation();
}
