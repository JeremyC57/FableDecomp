// std::_List_base<CCountedPointer<CVillageTaskSecuritySweep> >::_List_base(const allocator&) -- allocate the head node and link it to itself
// Leaf: ??0?$_List_base@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F2AF.
// Identity: CTCVillage::CTCVillage 0x0065B400 constructs its member SecuritySweepTasks (Ego_r.pdb std::list<CCountedPointer<CVillageTaskSecuritySweep> >) through this call; the member order separates
//   the ten byte-identical constructors. STLport 4.6 _list.h spelling, form of the landed 0x0053C94A.
// Callee: malloc 0x00BFEA0E. Was the propagated label DoublyLinkedList_InitializeEmpty.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskSecuritySweep;
template std::_List_base<CCountedPointer<CVillageTaskSecuritySweep>, std::allocator<CCountedPointer<CVillageTaskSecuritySweep> > >::_List_base(const std::allocator<CCountedPointer<CVillageTaskSecuritySweep> >&);
