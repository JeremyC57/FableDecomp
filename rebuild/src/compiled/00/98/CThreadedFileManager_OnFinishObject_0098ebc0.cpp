// CThreadedFileManager::OnFinishObject(CFileObject*) -- call the callback outside the lock, then forget the object unless it stays queued
// Leaf: ?OnFinishObject@CThreadedFileManager@@AAEXPAVCFileObject@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0098EBC0. Name: FableWin.pdb and Ego_r.pdb.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include "engine/CThreadedFileManager.h"
#include "engine/CThreadedFileCallback.h"
void CThreadedFileManager::OnFinishObject(CFileObject* object)
{
    if (object->Desc.PCallback) {
        LeaveCriticalSection(&CriticalSection);
        object->Desc.PCallback->OnFileReadCompletion(true);
        EnterCriticalSection(&CriticalSection);
        object->Desc.PCallback = 0;
    }
    object->LoadingStatus = FILE_LOADING_STATUS_FINISHED;
    CurrentlyReadingObject = 0;
    if (!object->Desc.QueueWhenFinished) {
        Objects.erase(object->UID);
        delete object;
    }
}
