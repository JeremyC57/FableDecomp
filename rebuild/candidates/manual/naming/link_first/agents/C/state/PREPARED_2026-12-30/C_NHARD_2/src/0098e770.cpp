// CThreadedFileManager::RemoveObjectFromPendingMap(CFileObject* object) -- takes a file object off its device/priority pending queue:
// when the queue's CurrentPosition iterator points at it the iterator is stepped on first, then the entry is erased by key
// Leaf: ?RemoveObjectFromPendingMap@CThreadedFileManager@@AAEXPAVCFileObject@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098E770, length 91 bytes, `ret 4`.
// Identity: Ego_r.pdb 0x00AE9420 / FableWin.pdb 0x0300DBE0 ?RemoveObjectFromPendingMap@CThreadedFileManager@@AAEXPAVCFileObject@1@@Z
//   (private; CFileObject is the nested class).
// Callees: the pending map's _M_find @ 0x0098FE70 (through the inline find), the map iterator's operator++ @ 0x0098F9D0, the map's
//   erase(const key_type&) @ 0x00990CD0.
// Model: engine/CThreadedFileManager.h (_CLOSE_STREAMS_PASS30 in-class body: the device through PeekDeviceID, the stored
//   CurrentPosition compared with the found iterator) on stlport/fable_map.h. Retail inlines this member into its same-TU caller
//   CloseAllStreamsForFile (0x0098E7D0), whose row compiles the header body and emits it as a pick-any COMDAT; this owner emits the
//   same pick-any from the same body (GOTCHAS nf88 / EXTRA_RULES 2026-11-20 explicit-instantiation scaffolding for a private
//   member), so the two link without LNK2005. The out-of-line callers 0x0098EB20 / 0x0098EFF0 see it declaration-only
//   (FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL).
// wfm4 TFM: was a row-local model (global CFileObject / CPendingMap / CPendingIterator stand-ins) under the public
//   `QAEXPAUCFileObject@@@Z` spelling; its find / erase / operator++ bindings were the stand-ins ?find@CPendingMap / ?erase@CPendingMap
//   / ??ECPendingIterator.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CTHREADEDFILE_FIND_TEMPLATES   // _Rb_tree::_M_find 0x0098FE70 is a member template
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include "engine/CThreadedFileManager.h"

namespace {
// Fidelity: scaffolding, not retail: names the header's inline (private) RemoveObjectFromPendingMap in an explicit instantiation,
// where access is not checked, so this object emits it out of line as a pick-any COMDAT (retail's 0x0098E770), the same COMDAT the
// inlining includer 0x0098E7D0 emits. Internal to this TU (?A0x namespace); nothing calls it.
template <class MemberType, MemberType Member>
class CRemoveObjectFromPendingMapReference {
public:
    static MemberType Reference() { return Member; }
};
template class CRemoveObjectFromPendingMapReference<void (CThreadedFileManager::*)(CThreadedFileManager::CFileObject*),
                                                    &CThreadedFileManager::RemoveObjectFromPendingMap>;
}
