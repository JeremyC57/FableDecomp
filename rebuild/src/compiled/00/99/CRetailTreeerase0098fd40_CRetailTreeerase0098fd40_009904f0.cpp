// std::_Rb_tree<...>::~_Rb_tree() of the map<CThreadedFileManager::CPendingObjectSortKey, CThreadedFileManager::CFileObject*> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree
//   holds nodes, _M_erase 0x0098FD40 on the root, then the header's left / parent / right reset and the count zeroed), then the inline
//   _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009904F0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_16, ruling R-B1-2): the tree type is the proven callee's: 0x0098FD40 is STLport _M_erase of the pending-object
//   map<CThreadedFileManager::CPendingObjectSortKey, CThreadedFileManager::CFileObject*> (CThreadedFileManager::CPendingObjectMap::Objects, Ego_r/FableWin TPI; see that row). Retail holds three
//   byte-identical bodies over that callee, 0x009904F0, 0x00990BD0 and 0x00991280 (no identical-code folding): the tree's destructor, the
//   map's and CPendingObjectMap's (each inlines this whole body).
// Order (R-B1-2 step 2): (a) FableWin.pdb names ??0CPendingObjectMap 0x0300CD90 directly followed by ??1CPendingObjectMap 0x0300CE00 (the
//   class's ctor / dtor pair); FableWin also holds the ~map spelling (Dinkumware build, same mangled name; 0x0300CED0) but no
//   STLport ??1?$_Rb_tree, and its STL addresses do not order retail's; (b) $MAP has no name at any of the three; (c) retail neighbours decide:
//   this body directly follows the tree's own constructor _Rb_tree::_Rb_tree() 0x009904B0 (agree_std), 0x00990BD0 directly follows
//   map::map() 0x00990B90 (agree_pdb), 0x00991280 directly follows CPendingObjectMap::CPendingObjectMap() 0x00991240 (agree_pdb): VC7.1
//   emitted each constructor and destructor together. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase0098fd40@@QAE@XZ over a local node model, shared with 0x00990BD0 / 0x00991280 (group-1 collision).
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_STLP_MAP
#include "engine/CThreadedFileManager.h"

template std::_Rb_tree<CThreadedFileManager::CPendingObjectSortKey, std::pair<CThreadedFileManager::CPendingObjectSortKey const, CThreadedFileManager::CFileObject*>, std::_Select1st<std::pair<CThreadedFileManager::CPendingObjectSortKey const, CThreadedFileManager::CFileObject*> >, std::less<CThreadedFileManager::CPendingObjectSortKey>, std::allocator<std::pair<CThreadedFileManager::CPendingObjectSortKey const, CThreadedFileManager::CFileObject*> > >::~_Rb_tree();
