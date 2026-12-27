// CForwardingFileManager::ReleaseFileObject: deletes a wrapper (0x00C33050 hands itself over). Descriptive.
// Leaf: ?ReleaseFileObject@CForwardingFileManager@@QAEXPAVCAudioFile@@@Z
// Naming (R1, 2026-12-24): the self was ?EditFrameUpdate@@YGXPAUObj@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1B930.
#include "libpk/CForwardingAudioFile.h"

void CForwardingFileManager::ReleaseFileObject(CAudioFile* file)
{
    delete file;
}
