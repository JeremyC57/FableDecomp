// Leaf: ?_M_destroy_nodes@?$_Deque_base@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@IAEXPAPAU?$pair@VCCharString@@J@2@0@Z
// protected: void __thiscall std::_Deque_base<struct std::pair<class CCharString, long>, class std::allocator<struct std::pair<class CCharString, long>>>::_M_destroy_nodes(struct std::pair<class CCharString, long> **, struct std::pair<class CCharString, long> **)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043F560.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_deque.h"
template void std::_Deque_base<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > >::_M_destroy_nodes(std::pair<CCharString, long>**, std::pair<CCharString, long>**);
