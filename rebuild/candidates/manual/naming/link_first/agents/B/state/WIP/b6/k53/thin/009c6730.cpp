// std::_List_base<CFileInstaller::CPendingWrite, std::allocator<CFileInstaller::CPendingWrite > >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@VCPendingWrite@CFileInstaller@@V?$allocator@VCPendingWrite@CFileInstaller@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C6730, 62 bytes, thiscall.
// Element type: CActiveFile::PendingWrites (Ego_r.pdb); called by ~CActiveFile 0x009C6DE0.
// Model: explicit instantiation of the shared header (as the landed 0x00436900).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CFileInstaller.h"
template std::_List_base<CFileInstaller::CPendingWrite, std::allocator<CFileInstaller::CPendingWrite > >::~_List_base();
