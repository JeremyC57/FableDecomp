// std::_List_base<CCountedPointer<CVillageTaskPickCrops>, std::allocator<CCountedPointer<CVillageTaskPickCrops> > >::~_List_base() -- clear (out of line 0x0065FECB), then free the sentinel node
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066063F, 23 bytes, thiscall; size TU
// Identity: its only call is ~CTCVillage 0x0065B598 for CropTasks +0x58 (Ego_r.pdb member type). A 5-byte jump to this address stands behind the list constructor: that jump is ~list, the body is ~_List_base (LISTDTOR).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
class CVillageTaskPickCrops;
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
template std::_List_base<CCountedPointer<CVillageTaskPickCrops>, std::allocator<CCountedPointer<CVillageTaskPickCrops> > >::~_List_base();
