// std::map<CThreadedFileManager::CPendingObjectSortKey, CThreadedFileManager::CFileObject*>: the tree's _M_find(key) const -- the node of the key, or the header
// Leaf: ??$_M_find@VCPendingObjectSortKey@CThreadedFileManager@@@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@1@ABVCPendingObjectSortKey@CThreadedFileManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0098FE70, 150 bytes, `ret 4`, the node pointer in eax.
// Callers: CThreadedFileManager::RemoveObjectFromPendingMap 0x0098E770, CloseAllStreamsForFile 0x0098E7D0, and 0x009902B5, 0x00990415.
// The compare is CPendingObjectSortKey::operator< of engine/CThreadedFileManager.h, expanded.
// TU: thin row of 0x0098E770, the caller that writes this pick-any copy; the types are private to the class, so no row can name them by itself.
#include "../src/compiled/00/98/CThreadedFileManager_RemoveObjectFromPendingMap_0098e770.cpp"
