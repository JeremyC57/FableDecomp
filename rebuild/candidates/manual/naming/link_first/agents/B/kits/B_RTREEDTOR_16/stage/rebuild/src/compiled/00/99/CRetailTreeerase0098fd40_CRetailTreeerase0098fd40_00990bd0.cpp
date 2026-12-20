// std::map<CThreadedFileManager::CPendingObjectSortKey, CThreadedFileManager::CFileObject*>::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline
//   (clear(): _M_erase 0x0098FD40 on the root when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@VCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@std@@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00990BD0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_16, ruling R-B1-2): map<CThreadedFileManager::CPendingObjectSortKey, CThreadedFileManager::CFileObject*> (CThreadedFileManager::CPendingObjectMap::Objects), whose tree's _M_erase
//   is the proven callee 0x0098FD40. Byte-identical twin of 0x009904F0 (~_Rb_tree) and 0x00991280 (~CPendingObjectMap). Order: this body
//   directly follows map::map() 0x00990B90 (agree_pdb), the container's constructor (VC7.1 emits a container's constructor and destructor
//   together); see 0x009904F0 for the checks (spelling in FableWin.pdb's name set: no descriptive line, A log 2643;
//   the order doubt is on the twin's line).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase0098fd40@@QAE@XZ over a local node model, shared with 0x009904F0 / 0x00991280 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_STLP_MAP
#include "engine/CThreadedFileManager.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<CThreadedFileManager::CPendingObjectSortKey, CThreadedFileManager::CFileObject*>::~map();
