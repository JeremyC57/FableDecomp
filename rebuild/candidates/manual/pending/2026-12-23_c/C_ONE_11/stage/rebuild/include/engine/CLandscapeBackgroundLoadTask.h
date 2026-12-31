#ifndef FABLE_ENGINE_CLANDSCAPEBACKGROUNDLOADTASK_H
#define FABLE_ENGINE_CLANDSCAPEBACKGROUNDLOADTASK_H
// CLandscapeBackgroundLoadTask, engine_landscape_background_tree_node.hpp: members, offsets and access from Ego_r.pdb and FableWin.pdb
// (size 0x10, no vtable). The one body of its destructor for the rows of engine_landscape_background_tree_node.cpp.
// A unit that has its own class CLandscapeBackgroundSubNodeSplitBranch defines
// FABLE_RETAIL_CLANDSCAPEBACKGROUNDLOADTASK_SPLIT_BRANCH_IN_UNIT and includes this header after that class: the destructor needs it complete.
#ifndef FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST
#endif
#include "engine/CEngineStaticMapFileBlockManager.h"
#ifndef FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#endif
#include "engine/CEngineLandscapeMemoryManager.h"
#ifndef FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#endif
#include "engine/CEngineLandscapeRenderer.h"
#ifndef FABLE_RETAIL_CLANDSCAPEBACKGROUNDLOADTASK_SPLIT_BRANCH_IN_UNIT
#ifndef FABLE_RETAIL_VT_CLANDSCAPEBACKGROUNDSUBNODESPLITBRANCH
#define FABLE_RETAIL_VT_CLANDSCAPEBACKGROUNDSUBNODESPLITBRANCH
#endif
#include "engine/CLandscapeBackgroundSubNodeSplitBranch.h"
#endif

struct CLandscapeBackgroundLoadTask {
    CLandscapeBackgroundSubNodeSplitBranch* LoadingTree;      // +0x00
    CEngineStaticMapFileBlockManager*       FileBlockManager; // +0x04
    long                                    FileBlockPos;     // +0x08
    unsigned char                           LOD;              // +0x0c
    bool                                    IsPatchLoadTask;  // +0x0d
    bool                                    BlockLoading;     // +0x0e
    // 0x00BF63E0, .cpp 21-28 in FableWin.pdb: an ordinary function in retail. In the class (pick-any) until the rows of the file are one unit,
    // because the deleting destructor 0x00BF8C10 of the same file has this body in place.
    ~CLandscapeBackgroundLoadTask()
    {
        if (LoadingTree)
            delete LoadingTree;
        if (BlockLoading)
            FileBlockManager->ReleaseRequest(FileBlockPos);
    }
    void ReleaseFileBlockLoad();                              // 0x00BF6410
    static void operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }   // .hpp 260
};

FABLE_STATIC_ASSERT_AT(46, sizeof(CLandscapeBackgroundLoadTask) == 0x10);
FABLE_STATIC_ASSERT_AT(47, offsetof(CLandscapeBackgroundLoadTask, BlockLoading) == 0xe);

#endif // FABLE_ENGINE_CLANDSCAPEBACKGROUNDLOADTASK_H
