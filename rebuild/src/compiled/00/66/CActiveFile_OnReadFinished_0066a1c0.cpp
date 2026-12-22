// std::_List_base<CCountedPointer<CCreatureActionBase>, std::allocator<CCountedPointer<CCreatureActionBase> > >::~_List_base() -- clear (out of line 0x00669B50), then free the sentinel node
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCCreatureActionBase@@@@V?$allocator@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066A1C0, 25 bytes, thiscall
// Identity: its only caller is the deleting destructor of NTCScriptedControl::CActionFireProjectileWeapon 0x00719CB0 (+0x18); the callee is the landed clear of this list. A 5-byte jump to this address stands behind the list constructor: that jump is ~list, the body is ~_List_base (LISTDTOR).
// B_SH_SORT_SKELMORPH (2026-12-22): was landed as CActiveFile::OnReadFinished. Bytes unchanged.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
class CCreatureActionBase;
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
template std::_List_base<CCountedPointer<CCreatureActionBase>, std::allocator<CCountedPointer<CCreatureActionBase> > >::~_List_base();
