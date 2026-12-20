// 00bf7370 CLandscapeBackgroundTreeNode::SetVisibilityFlagAndUpdateParentChain
// Leaf: ?SetVisibilityFlagAndUpdateParentChain@CLandscapeBackgroundTreeNode@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF7370, oracle length 43 bytes; Ego_r.pdb 0x00A3EBA0 / FableWin.pdb 0x02DE6100.
// Retail bytes:  mov al,[esp+4] ; cmp [ecx+0E4h],al ; je R ; mov [ecx+0E4h],al ; mov byte ptr [ecx+0E5h],1 ; mov ecx,[ecx+9Ch] ; test ecx,ecx ; je R ; call CLandscapeBackgroundTreeNode::UpdateParentChainVisibilityFlag ; R: ret 4
// engine/CLandscapeBackgroundTreeNode.h (the retail layout: Parent +0x9C, VisibleLastFrame +0xE4, VisibleLastFrameHasBeenUpdated +0xE5).
// When the visibility changes it is recorded, flagged as updated, and the parent re-derives its own flag from its children
// (UpdateParentChainVisibilityFlag 0x00BF6AC0). Both members are declared by the opt-in FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_VISIBILITY.
// Home form (a): defined inline here and emitted through the address-of helper below (0x00BF6AC0 emits a pick-any copy of it).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_VISIBILITY
#include "engine/CLandscapeBackgroundTreeNode.h"
inline void CLandscapeBackgroundTreeNode::SetVisibilityFlagAndUpdateParentChain(bool visible)
{
    if (VisibleLastFrame != visible) {
        VisibleLastFrame = visible;
        VisibleLastFrameHasBeenUpdated = true;
        if (Parent)
            Parent->UpdateParentChainVisibilityFlag();
    }
}
namespace {
// Fidelity: scaffolding, not retail: the address of the inline SetVisibilityFlagAndUpdateParentChain, so this TU emits its pick-any
// COMDAT (the home; 0x00BF6AC0, its retail TU-mate, emits the same pick-any copy). Internal to this TU.
typedef void (CLandscapeBackgroundTreeNode::*SetVisibilityFlagAndUpdateParentChainPtr)(bool);
template<SetVisibilityFlagAndUpdateParentChainPtr F> struct CAddressOfSetVisibilityFlagAndUpdateParentChain { static SetVisibilityFlagAndUpdateParentChainPtr Get() { return F; } };
template struct CAddressOfSetVisibilityFlagAndUpdateParentChain<&CLandscapeBackgroundTreeNode::SetVisibilityFlagAndUpdateParentChain>;
}
