// CThreadedFileManager::RemoveObject(unsigned long uid) -- under the lock, finds the file object by UID; a still-pending object is
// first taken off its device queue; an object being read (status 1..3) is kept and false returned; otherwise the object is deleted
// (its destructor frees the OVERLAPPED block) and the map entry erased (true)
// Leaf: ?RemoveObject@CThreadedFileManager@@QAE_NK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098EB20, length 155 bytes (padded to 160), `ret 4`.
// Identity: Ego_r.pdb 0x00AE97C0 / FableWin.pdb 0x0300EC10 ?RemoveObject@CThreadedFileManager@@QAE_NK@Z.
// Callees: EnterCriticalSection / LeaveCriticalSection (IAT 0x0143FE0C / 0x0143FE10), the Objects map's find @ 0x009902D0 (iterator
//   through a hidden pointer), RemoveObjectFromPendingMap @ 0x0098E770, GlobalFree (IAT 0x0143FDF8, the inline ~CFileObject),
//   operator delete @ 0x00BFE9BC, the map's erase(iterator) @ 0x00990430 (iterator by value, rebuilt in delete's dead argument slot).
// Model: engine/CThreadedFileManager.h (_REMOVE_OBJECT_PASS30 declaration, the _CLOSE_STREAMS_PASS30 ~CFileObject) on
//   stlport/fable_map.h. find is declared only (FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL): retail re-reads the found
//   iterator from its frame slot after the three calls (0x0098EB8B), which a visible body lets VC7.1 keep in a register (170 v 156
//   bytes); erase(iterator) is the FABLE_RETAIL_STLP_TREE_ERASE declaration (out of line in retail).
// wfm4 TFM: was a row-local model whose find / erase / RemoveObjectFromPendingMap bindings were the stand-ins ?find@CObjectMap /
//   ?erase@CObjectMap and the public `QAEXPAUCFileObject@@@Z` spelling.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL   // _Rb_tree::find 0x009902D0, a member template, declared only
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_OBJECT_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED   // _TREE_BOUNDS_OUTOFLINE leaves the erase bodies out: no copy of erase(first, last)
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include "engine/CThreadedFileManager.h"

bool CThreadedFileManager::RemoveObject(unsigned long uid)
{
    EnterCriticalSection(&CriticalSection);
    std::map<unsigned long, CFileObject*>::iterator itr = Objects.find(uid);
    if (itr != Objects.end()) {
        CFileObject* obj = itr->second;
        if (obj->LoadingStatus == FILE_LOADING_STATUS_PENDING)
            RemoveObjectFromPendingMap(obj);
        if (obj->LoadingStatus == FILE_LOADING_STATUS_PENDING_LOCKED || obj->LoadingStatus == FILE_LOADING_STATUS_READING ||
            obj->LoadingStatus == FILE_LOADING_STATUS_READ_COMPLETED) {
            LeaveCriticalSection(&CriticalSection);
            return false;
        }
        delete obj;
        Objects.erase(itr);
    }
    LeaveCriticalSection(&CriticalSection);
    return true;
}
