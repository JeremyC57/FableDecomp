// CThreadedFileManager::WaitForObjectToFinish(unsigned long uid) -- under the lock, when the file object is known and not finished: raise it to priority 6, then keep releasing the lock, waking the loader thread and yielding until the object is gone or finished
// Leaf: ?WaitForObjectToFinish@CThreadedFileManager@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098F1E0, length 179 bytes (`ret 4`; 192 with padding).
// Callees: EnterCriticalSection / LeaveCriticalSection / SetEvent / SleepEx (IAT 0x0143FE0C / 0x0143FE10 /
// 0x0143FDE0 / 0x0143FDDC), the Objects map find @ 0x009902D0 (iterator through a hidden pointer, key by reference),
// CThreadedFileManager::SetObjectPriority(unsigned long, EThreadedFilePriority) @ 0x0098EFF0.
// Shape: FableWin.pdb 0x0300E900 (the debug build of the same function): one early exit that unlocks and returns, then `while (true)` with an iterator of
//   its own and the same exit. In the release build both iterators stand in one frame word (0x0098F20D, 0x0098F247), so the first one ends before
//   SetObjectPriority. find is declared only, as in RemoveObject 0x0098EB20: both lookups are calls in retail (0x0098F208, 0x0098F242).
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL   // _Rb_tree::find 0x009902D0, a member template, declared only
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_CTHREADEDFILEMANAGER_SETOBJECTPRIORITY
#define FABLE_RETAIL_BANK_WAIT_PASS33
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include "engine/CThreadedFileManager.h"

void CThreadedFileManager::WaitForObjectToFinish(unsigned long uid)
{
    EnterCriticalSection(&CriticalSection);
    {
        std::map<unsigned long, CFileObject*>::iterator itr = Objects.find(uid);
        if (itr == Objects.end() || itr->second->LoadingStatus == FILE_LOADING_STATUS_FINISHED) {
            LeaveCriticalSection(&CriticalSection);
            return;
        }
    }
    SetObjectPriority(uid, THREADED_FILE_PRIORITY_BLOCKING);
    while (true) {
        std::map<unsigned long, CFileObject*>::iterator itr = Objects.find(uid);
        if (itr == Objects.end() || itr->second->LoadingStatus == FILE_LOADING_STATUS_FINISHED) {
            LeaveCriticalSection(&CriticalSection);
            return;
        }
        LeaveCriticalSection(&CriticalSection);
        SetEvent(Event);
        SleepEx(0, TRUE);
        EnterCriticalSection(&CriticalSection);
    }
}
