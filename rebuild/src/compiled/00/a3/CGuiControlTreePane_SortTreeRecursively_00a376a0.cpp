// std::_List_base<CClass*, std::allocator<CClass*> >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A376A0, 62 bytes, thiscall. The 5-byte jump to it at 0x00A37780 is ~list.
// Element type: CClassFactory::ClassList and CClassTypeInfo::TypeList (Ego_r.pdb: list<CClass*>); called by ~CClassFactory 0x00A37360.
// Model: explicit instantiation of the shared header (as the landed 0x006F09D0).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CClass;
template std::_List_base<CClass*, std::allocator<CClass*> >::~_List_base();
