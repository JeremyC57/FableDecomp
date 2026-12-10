// CLandscapeBackgroundTreeNode::StartPatchLoadTask(long lod, CEngineStaticMapFileBlockManager* file_block_manager, bool low_priority) --
// allocate the node's async load task for one LOD band's sub-patch data (owner = this node) and queue that band's file block with the
// block manager; false when the allocation fails
// Leaf: ?StartPatchLoadTask@CLandscapeBackgroundTreeNode@@AAE_NJPAVCEngineStaticMapFileBlockManager@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF65B0, 124 bytes.
// Names: self Ego_r.pdb 00a3d880 / FableWin.pdb 02de1f40, private (AAE) in both; parameters lod / file_block_manager / low_priority from FableWin.pdb.
// FIX3 r4 (2026-12-10): re-authored on the shared engine/CLandscapeBackgroundTreeNode.h (STATICLOD opt-in from r2_tree_staticlod) from the
//   FableWin debug body 02de1f40 (asserts compiled out; GetLodBandInfo(lod) per access, inline in retail); was a row-local tree-node model
//   with the member public (?StartPatchLoadTask@...@@QAE...).
// CLandscapeBackgroundLoadTask has no shared header: the row-local model is the Ego_r.pdb layout (16 bytes: LoadingTree, FileBlockManager,
//   FileBlockPos, LOD, IsPatchLoadTask, BlockLoading) with FableWin's ctor ??0CLandscapeBackgroundLoadTask@@QAE@_NJJPAVCEngineStaticMapFileBlockManager@@@Z
//   (02de1ef0: is_patch, file_block_pos, lod, block_manager; BlockLoading left unset) and class operator new / placement delete
//   ??2 / ??3CLandscapeBackgroundLoadTask@@SI...PAVCMovableResource@@@Z (FableWin 02ddffa0: GPLandscapeRenderer->GetMemoryManager()->AllocVirtual),
//   all inline in retail.
// Callees: CEngineLandscapeMemoryManager::AllocVirtual 0x00BD9AF0, CEngineStaticMapFileBlockManager::AddRequest 0x00BE06B0;
//   global NEngineInternal::GPLandscapeRenderer 0x01436EA8.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_UPDATEBACKGROUNDLOD
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_STATICLOD
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_ADDREQUEST
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#include "engine/CLandscapeBackgroundTreeNode.h"
#include "engine/CEngineStaticMapFileBlockManager.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"

class CLandscapeBackgroundSubNodeSplitBranch;
struct CLandscapeBackgroundLoadTask {
    CLandscapeBackgroundSubNodeSplitBranch* LoadingTree;
    CEngineStaticMapFileBlockManager* FileBlockManager;
    long FileBlockPos;
    unsigned char LOD;
    bool IsPatchLoadTask;
    bool BlockLoading;
    CLandscapeBackgroundLoadTask(bool is_patch, long file_block_pos, long lod, CEngineStaticMapFileBlockManager* block_manager)
        : LoadingTree(0), FileBlockManager(block_manager), FileBlockPos(file_block_pos), LOD((unsigned char)lod), IsPatchLoadTask(is_patch) {}
    static void* __fastcall operator new(unsigned int size, CMovableResource* owner)
    {
        return NEngineInternal::GPLandscapeRenderer->GetMemoryManager()->AllocVirtual(size, owner);
    }
    static void __fastcall operator delete(void*, CMovableResource*) {}
};

bool CLandscapeBackgroundTreeNode::StartPatchLoadTask(long lod, CEngineStaticMapFileBlockManager* file_block_manager, bool low_priority)
{
    AsyncLoadTask = new (this) CLandscapeBackgroundLoadTask(true, GetLodBandInfo(lod).FileBlockPos, lod, file_block_manager);
    if (AsyncLoadTask) {
        file_block_manager->AddRequest(GetLodBandInfo(lod).FileBlockPos, GetLodBandInfo(lod).FileBlockSize, low_priority);
        AsyncLoadTask->BlockLoading = true;
        return true;
    }
    return false;
}
