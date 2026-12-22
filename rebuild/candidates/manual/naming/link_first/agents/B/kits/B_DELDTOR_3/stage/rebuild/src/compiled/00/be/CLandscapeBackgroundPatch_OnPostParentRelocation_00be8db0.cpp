// CLandscapeBackgroundPatch::OnPostParentRelocation(CLandscapeBackgroundTreeNode*) -- the tree node that owns the patch moved: store its new address.
// Leaf: ?OnPostParentRelocation@CLandscapeBackgroundPatch@@UAEXPAVCLandscapeBackgroundTreeNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE8DB0, slot 8 of the class table 0x012A803C.
// Naming (2026-12-22, kit B_DELDTOR_3): ?OnPostParentRelocation@CLandscapeBackgroundPatch@@UAEXPAVCLandscapeBackgroundTreeNode@@@Z (Ego_r.pdb + FableWin.pdb), on the shared class; slot of the retail class table 0x012A803C.
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_VIRTUALS
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CLandscapeBackgroundPatch.h"

void CLandscapeBackgroundPatch::OnPostParentRelocation(CLandscapeBackgroundTreeNode* parent)
{
    Parent = parent;
}
