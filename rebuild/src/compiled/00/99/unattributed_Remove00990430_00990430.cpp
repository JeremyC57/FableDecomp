// std::_Rb_tree<unsigned long, pair<const unsigned long, CThreadedFileManager::CFileObject*>, ..>::erase(iterator position) -- STLport 4.6
//   _tree.h: rebalance the node out of the tree, destroy the value, free the node, --node count
// Leaf: ?erase@?$_Rb_tree@KU?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@U?$_Select1st@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00990430, 50 bytes, thiscall, `ret 4`.
// Callees: _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E, free 0x00BFEA14 (allocator::deallocate).
// Identity: STLport 4.6 _Rb_tree::erase(iterator) of CThreadedFileManager's map<unsigned long, CFileObject*> Objects, spelt as its binder
//   CThreadedFileManager::RemoveObject 0x0098EB20 binds it (reloc_bindings; that TU declares it only, FABLE_RETAIL_STLP_TREE_ERASE). In no
//   PDB name set (DESCRIPTIVE, one-source:caller-binding).
// Shape: the shared stlport/fable_map.h body (FABLE_RETAIL_STLP_TREE_ERASE + FABLE_RETAIL_STLP_TREE_ERASE_BODY) under the binder's
//   opt-ins, explicitly instantiated (this row's home). The element is the private nested CThreadedFileManager::CFileObject: VC7.1 RTM
//   3077 applies access checking to the explicit instantiation (C2248 without the opt-in), so the row defines the header's per-TU
//   FABLE_RETAIL_CTHREADEDFILEMANAGER_CFILEOBJECT_PUBLIC, which re-exposes only that nested name (access is not in the mangled name).
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_OBJECT_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_CTHREADEDFILE_OBJECT_FIND_DECL
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED   // _TREE_BOUNDS_OUTOFLINE leaves the erase bodies out: no copy of erase(first, last)
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CTHREADEDFILEMANAGER_CFILEOBJECT_PUBLIC
#include "engine/CThreadedFileManager.h"
typedef std::pair<const unsigned long, CThreadedFileManager::CFileObject*> TFileObjectValue;
typedef std::_Rb_tree<unsigned long, TFileObjectValue, std::_Select1st<TFileObjectValue>, std::less<unsigned long>, std::allocator<TFileObjectValue> > TFileObjectTree;
template void TFileObjectTree::erase(TFileObjectTree::iterator);
