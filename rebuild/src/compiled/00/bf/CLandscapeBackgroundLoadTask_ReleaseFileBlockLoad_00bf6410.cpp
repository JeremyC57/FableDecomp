// Leaf: ?ReleaseFileBlockLoad@CLandscapeBackgroundLoadTask@@QAEXXZ
// CLandscapeBackgroundLoadTask::ReleaseFileBlockLoad() -- when the file-block request (+8) was issued (+0xe) release it from the block manager (+4, 0x00BE0400) and clear the flag
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF6410, length 28 bytes.
// Callee: CEngineStaticMapFileBlockManager::ReleaseRequest @ 0x00BE0400. Shape: the flag byte in al, the request loaded before the manager, `this` in esi, `ret`.
#include "engine/CLandscapeBackgroundLoadTask.h"

void CLandscapeBackgroundLoadTask::ReleaseFileBlockLoad()
{
    if (BlockLoading) {
        FileBlockManager->ReleaseRequest(FileBlockPos);
        BlockLoading = false;
    }
}