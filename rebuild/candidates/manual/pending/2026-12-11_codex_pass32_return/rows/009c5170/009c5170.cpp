// Leaf: ??1CFileInstaller@@UAE@XZ
// Retail-volatile: worker completion and exit members are volatile in both original PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#define FABLE_RETAIL_FILE_INSTALLER_SHUTDOWN_PASS32
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "engine/CFileInstaller.h"
#include "engine/CCriticalSectionLock.h"
#include "fable_assert.h"
CFileInstaller::~CFileInstaller()
{
    FABLE_RETAIL_ASSERT_ARM(IsComplete());
    {
        CCriticalSectionLock lock(CriticalSection, false);
        ClearBuffers();
        ExitThread = true;
        SetEvent(Event);
        SetEvent(DecompressionEvent);
        while (!ThreadFinished || !DecompressionThreadFinished) {
            lock.Release();
            Sleep(0);
            lock.Lock();
        }
        CloseHandle(Event);
        CloseHandle(DecompressionEvent);
        CloseHandle(PauseStartEvent);
        CloseHandle(PauseFinishEvent);
    }
    DeleteCriticalSection(&CriticalSection);
}
