// std::_List_base<CFileInstaller::CActiveRead*, std::allocator<CFileInstaller::CActiveRead* > >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@PAVCActiveRead@CFileInstaller@@V?$allocator@PAVCActiveRead@CFileInstaller@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C67D0, 62 bytes, thiscall.
// Element type: CActiveFile::PendingDecompression (Ego_r.pdb); called by ~CActiveFile 0x009C6DE0.
// Model: explicit instantiation of the shared header (as the landed 0x00436900).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CFileInstaller.h"
template std::_List_base<CFileInstaller::CActiveRead*, std::allocator<CFileInstaller::CActiveRead* > >::~_List_base();
