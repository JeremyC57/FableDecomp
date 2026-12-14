// Leaf: ?SetBlockToHighPriority@CEngineStaticMapFileBlockManager@@QAEXJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STATIC_MAP_PRIORITY_PASS33
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_CHANGELOADINGPRIORITY
#include "engine/EThreadedFilePriority.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CEngineStaticMapFileBlockManager.h"

// Ego_r and FableWin S_PUB32 ?StaticMapLoadingPriority@@3JA.
extern long StaticMapLoadingPriority;

void CEngineStaticMapFileBlockManager::SetBlockToHighPriority(long index)
{
    CFileBlock& block = Blocks.find(index)->second;
    if (block.LowPriority) {
        block.LoadingData->ChangeLoadingPriority((EThreadedFilePriority)StaticMapLoadingPriority);
        block.LowPriority = false;
    }
}
