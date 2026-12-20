// std::_Rb_tree<...>::clear() of the map<CThreadedFileManager::CPendingObjectSortKey, CThreadedFileManager::CFileObject*> tree -- STLport 4.6 _tree.h clear(): when the tree
//   holds nodes, _M_erase 0x0098FD40 on the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009900B0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_16): the tree type is the proven callee's (0x0098FD40, _M_erase of the pending-object map's tree). This is the
//   only out-of-line clear body over that callee in Fable.exe (the tree's erase(first, last) 0x009905D0 inlines its own), so it is the tree's
//   own clear, by the landed precedent (_Rb_tree::clear 0x004CFF70 / 0x004E7720; same reading as kit B_RTREECLEAR_2). Best-evidence name
//   (descriptive_names.tsv line).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision, 38 bodies on B_LIST).
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_STLP_MAP
#include "engine/CThreadedFileManager.h"

template void std::_Rb_tree<CThreadedFileManager::CPendingObjectSortKey, std::pair<CThreadedFileManager::CPendingObjectSortKey const, CThreadedFileManager::CFileObject*>, std::_Select1st<std::pair<CThreadedFileManager::CPendingObjectSortKey const, CThreadedFileManager::CFileObject*> >, std::less<CThreadedFileManager::CPendingObjectSortKey>, std::allocator<std::pair<CThreadedFileManager::CPendingObjectSortKey const, CThreadedFileManager::CFileObject*> > >::clear();
