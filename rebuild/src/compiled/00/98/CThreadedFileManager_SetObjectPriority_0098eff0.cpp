// CThreadedFileManager::SetObjectPriority(unsigned long uid, EThreadedFilePriority priority) -- under the lock, finds the file object
// by UID; when its priority changes while it is still pending (status 0 or 1) it is taken off its old device queue, given the new
// priority and re-inserted into DeviceQueue[device][priority]
// Leaf: ?SetObjectPriority@CThreadedFileManager@@QAEXKW4EThreadedFilePriority@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098EFF0, length 149 bytes (padded to 160), `ret 8`.
// Identity: Ego_r.pdb 0x00AE9D40 / FableWin.pdb 0x0300FF00 ?SetObjectPriority@CThreadedFileManager@@QAEXKW4EThreadedFilePriority@@@Z.
// Callees: EnterCriticalSection / LeaveCriticalSection (IAT 0x0143FE0C / 0x0143FE10), the Objects map's find @ 0x009902D0,
//   RemoveObjectFromPendingMap @ 0x0098E770, the pending map's operator[](const CPendingObjectSortKey&) @ 0x00991350.
// Model: engine/CThreadedFileManager.h (FABLE_RETAIL_CTHREADEDFILEMANAGER_SETOBJECTPRIORITY declaration, wfm4 TFM) on
//   stlport/fable_map.h (map::operator[] declared only, as STLport's out-of-line instance). Shape: the named `device` local read after
//   the Priority store, then the sort key, gives retail's order (PFile load hoisted above the store, DeviceID after it, the key store
//   right before the operator[] call, 0x0098F06D); with the device read inside the subscript the key store moves up beside the
//   Priority store (151 v 151, three probes).
// wfm4 TFM: was a row-local model with same-TU strong bodies under stand-in names (CObjectMap::TreeFind for 0x009902D0,
//   CPendingMap::operator[] through PendingSlot_00991350 for 0x00991350) and the self spelled with a long priority (QAEXKJ@Z).
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CTHREADEDFILE_FIND_TEMPLATES   // _Rb_tree::find 0x009902D0 is a member template
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_CTHREADEDFILEMANAGER_SETOBJECTPRIORITY
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED   // _TREE_BOUNDS_OUTOFLINE leaves the erase bodies out: no copy of erase(first, last)
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include "engine/CThreadedFileManager.h"

void CThreadedFileManager::SetObjectPriority(unsigned long uid, EThreadedFilePriority priority)
{
    EnterCriticalSection(&CriticalSection);
    std::map<unsigned long, CFileObject*>::iterator itr = Objects.find(uid);
    if (itr == Objects.end()) {
        LeaveCriticalSection(&CriticalSection);
        return;
    }
    CFileObject* obj = itr->second;
    if (obj->Desc.Priority != priority) {
        if (obj->LoadingStatus == FILE_LOADING_STATUS_PENDING || obj->LoadingStatus == FILE_LOADING_STATUS_PENDING_LOCKED) {
            RemoveObjectFromPendingMap(obj);
            obj->Desc.Priority = priority;
            EThreadedFileDeviceID device = obj->PFile->PeekDeviceID();
            CPendingObjectSortKey sort_key;
            sort_key.Object = obj;
            DeviceQueue[device][priority].Objects[sort_key] = obj;
        }
    }
    LeaveCriticalSection(&CriticalSection);
}
