// std::_List_base<CCountedPointer<CVillageTaskHorn>, std::allocator<CCountedPointer<CVillageTaskHorn> > >::~_List_base() -- clear (out of line 0x0065FE69), then free the sentinel node
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00660611, 23 bytes, thiscall; size TU
// Identity: its only call is ~CTCVillage 0x0065B598 for HornTasks +0x50 (Ego_r.pdb member type). A 5-byte jump to this address stands behind the list constructor: that jump is ~list, the body is ~_List_base (LISTDTOR).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
class CVillageTaskHorn;
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
template std::_List_base<CCountedPointer<CVillageTaskHorn>, std::allocator<CCountedPointer<CVillageTaskHorn> > >::~_List_base();
