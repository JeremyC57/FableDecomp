// Leaf: ?OnPostRelocation@CLandscapeBackgroundTreeNode@@QAEXXZ
// CLandscapeBackgroundTreeNode::OnPostRelocation() -- after the node moved, re-register it as the owner of its sub node, its load task and the task's request object with the landscape memory manager, and tell the sub node and the request object their parent moved
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF6B70, length 128 bytes.
// Callees: CEngineLandscapeMemoryManager @ 0x00BD9AB0 (block, owner) through engine 0x01436EA8 -> +0x6b0,
//          OnPostParentRelocation (virtual slot 8, +0x20) on the sub node and on the task's request object.
// Shape: the manager is re-read from the engine global for every call (no local).
// Retail CLandscapeBackgroundTreeNode is 0xE8 bytes: every member from LODLoadInfo on sits 8 bytes below the
// Ego_r.pdb offsets (two containers ahead of it are 4 bytes smaller in the shipped build), so a retail-offset
// model is declared here instead of engine/CLandscapeBackgroundTreeNode.h.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE
#include "engine/CEngineLandscapeMemoryManager.h"
// Name-fix pass (2026-11-12, NF29): the engine global 0x01436EA8 is g_pLandscapeRenderer (descriptive, CEngineLandscapeRenderer*, MemoryManager
//   +0x6B0: engine/CEngineLandscapeRenderer.h), the spelling of the landed landscape rows; was SEngine_01436ea8 / g_pEngine_01436ea8.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#include "engine/CLandscapeBackgroundSubNodeBase.h" // slot 8 OnPostParentRelocation
class CEngineLandscapeMap;
struct CLandscapeBackgroundLoadTask {              // 16 bytes, no vtable; member names of Ego_r.pdb
    CLandscapeBackgroundSubNodeBase* LoadingTree;  // +0x00 (the PDB has the derived CLandscapeBackgroundSubNodeSplitBranch*)
    void*         FileBlockManager;                // +0x04
    long          FileBlockPos;                    // +0x08
    unsigned char LOD;                             // +0x0c
    bool          IsPatchLoadTask;                 // +0x0d
    bool          BlockLoading;                    // +0x0e
    unsigned char _pad0f;
};
class CLandscapeBackgroundTreeNode : public CMovableResource { public:
    unsigned char                    _pad04[0x88];
    long                             FileBlockPos;            // +0x8c
    long                             FileBlockSize;           // +0x90
    long                             OffsetIntoFileBlock;     // +0x94
    CLandscapeBackgroundLoadTask*    AsyncLoadTask;           // +0x98
    CLandscapeBackgroundTreeNode*    Parent;                  // +0x9c
    CLandscapeBackgroundSubNodeBase* SubNode;                 // +0xa0
    CEngineLandscapeMap*             Map;                     // +0xa4
    unsigned char                    BoundingBox[0x18];       // +0xa8
    unsigned char                    CameraUpdateThreshold[0x10]; // +0xc0
    long                             OcclusionTestHandle;     // +0xd0
    long                             CreationFlags;           // +0xd4
    unsigned short                   MapX;                    // +0xd8
    unsigned short                   MapY;                    // +0xda
    unsigned short                   Width;                   // +0xdc
    unsigned short                   Height;                  // +0xde
    unsigned char                    FirstBand;               // +0xe0
    unsigned char                    FirstNonSplitBand;       // +0xe1
    unsigned char                    LastBand;                // +0xe2
    bool                             TesselationValid;        // +0xe3
    bool                             VisibleLastFrame;        // +0xe4
    bool                             VisibleLastFrameHasBeenUpdated; // +0xe5
    bool                             HasSubPatchLoadInfo;     // +0xe6
    unsigned char                    _pad0e7;
    void OnPostRelocation();
};
void CLandscapeBackgroundTreeNode::OnPostRelocation()
{
    if (SubNode)
    {
        NEngineInternal::GPLandscapeRenderer->MemoryManager->SetVirtualBlockMovableResource(SubNode, this);
        SubNode->OnPostParentRelocation(this);
    }
    if (AsyncLoadTask)
    {
        NEngineInternal::GPLandscapeRenderer->MemoryManager->SetVirtualBlockMovableResource(AsyncLoadTask, this);
        if (AsyncLoadTask->LoadingTree)
        {
            NEngineInternal::GPLandscapeRenderer->MemoryManager->SetVirtualBlockMovableResource(AsyncLoadTask->LoadingTree, this);
            AsyncLoadTask->LoadingTree->OnPostParentRelocation(this);
        }
    }
}