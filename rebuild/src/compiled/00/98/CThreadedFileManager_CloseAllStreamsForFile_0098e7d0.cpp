// 0098e7d0 CThreadedFileManager::CloseAllStreamsForFile
// Flags: /O2 /Oy
// Inline-budget: header opt-in FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30 (stlport/fable_containers.h: #pragma optimize("s",on) region + FABLE_FORCEINLINE fill_n / __copy_trivial) -- keep STLport growth visible for the caller and size-optimize its weak body (vector<unsigned long> growth, EQ at 0x00464ACE).
//   The generic speed copy is 216 bytes, and declaration-only growth changes the leaf to 911 bytes.
// Leaf: ?CloseAllStreamsForFile@CThreadedFileManager@@QAEXPAVCThreadedFile@@@Z
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CTHREADEDFILE_FIND_TEMPLATES   // _Rb_tree::_M_find 0x0098FE70 and find 0x009902D0 are member templates
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include "engine/CThreadedFileManager.h"
#include "engine/CThreadedFileCallback.h"
#include "engine/CArray.h"

void CThreadedFileManager::CloseAllStreamsForFile(CThreadedFile* pfile)
{
    EnterCriticalSection(&CriticalSection);
    ++BlockPendingObjectProcessingRefCount;
    CArray<unsigned long> uids_in_file;
    {
        std::map<unsigned long, CFileObject*>::iterator it = Objects.begin();
        while (it != Objects.end()) {
            if (it->second->PFile == pfile)
                uids_in_file.push_back(it->first);
            ++it;
        }
    }
    // Inferred: both counted traversals written as while loops reproduce the three native lookup sites.
    long n = 0;
    while (n < uids_in_file.size()) {
        std::map<unsigned long, CFileObject*>::iterator itr = Objects.find(uids_in_file[n]);
        while (itr != Objects.end() && (itr->second->LoadingStatus == FILE_LOADING_STATUS_PENDING_LOCKED ||
            itr->second->LoadingStatus == FILE_LOADING_STATUS_READING ||
            itr->second->LoadingStatus == FILE_LOADING_STATUS_READ_COMPLETED)) {
            LeaveCriticalSection(&CriticalSection);
            SetEvent(Event);
            SleepEx(0, TRUE);
            EnterCriticalSection(&CriticalSection);
            itr = Objects.find(uids_in_file[n]);
        }
        if (itr != Objects.end()) {
            CFileObject& obj = *itr->second;
            if (obj.LoadingStatus == FILE_LOADING_STATUS_PENDING) {
                RemoveObjectFromPendingMap(&obj);
                if (obj.Desc.PCallback) {
                    LeaveCriticalSection(&CriticalSection);
                    obj.Desc.PCallback->OnFileReadCompletion(false);
                    EnterCriticalSection(&CriticalSection);
                    itr = Objects.find(uids_in_file[n]);
                }
            }
            if (itr != Objects.end()) {
                delete itr->second;
                Objects.erase(itr);
            }
        }
        ++n;
    }
    --BlockPendingObjectProcessingRefCount;
    LeaveCriticalSection(&CriticalSection);
}