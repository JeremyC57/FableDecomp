// std::_Rb_tree::find(const key_type& k) -- map<unsigned long, CThreadedFileManager::CFileObject*> lookup (STLport 4.6, iterator, the non-const overload): lower-bound walk from the root, end() unless the found node's key equals k
// Leaf: ??$find@K@?$_Rb_tree@KU?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@U?$_Select1st@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@@2@@1@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009902D0, 71 bytes, thiscall, `ret 8` (hidden iterator result + key reference); keys compare unsigned (`jb` / `jae`).
// Identity (sweep2 1b, owner decision 1b): callers CThreadedFileManager::RemoveObject 0x98EB20, SetObjectPriority 0x98EFF0, WaitForObjectToFinish 0x98F1E0 [QAE, non-const] (name-set constness in brackets); Ego_r.pdb CThreadedFileManager::Objects is map<unsigned long,CFileObject*>
//   The catalog name CRetailTree_ulongkey::find was a generated stand-in shared by every byte-identical body of this shape; retail has no
//   identical-code folding, so each address is one instantiation (value type and constness).
// Form: as row 0x00513420 (the same template function), shared headers.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CTHREADEDFILE_FIND_TEMPLATES
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_CTHREADEDFILEMANAGER_CFILEOBJECT_PUBLIC
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include "engine/CThreadedFileManager.h"
template std::_Rb_tree_iterator<std::pair<unsigned long const, CThreadedFileManager::CFileObject *>, std::_Nonconst_traits<std::pair<unsigned long const, CThreadedFileManager::CFileObject *> > > std::_Rb_tree<unsigned long, std::pair<unsigned long const, CThreadedFileManager::CFileObject *>, std::_Select1st<std::pair<unsigned long const, CThreadedFileManager::CFileObject *> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, CThreadedFileManager::CFileObject *> > >::find<unsigned long>(unsigned long const &);
