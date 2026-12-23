// std::_List_base<CCountedPointer<NUISystem::CAction> >::clear() -- STLport 4.6 list clear: destroy every counted pointer, free its node, then link the header node to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005356A0, 89 bytes, thiscall, speed TU.
// Identity: the landed 0x005357E0 (this list's ~_List_base) and 0x005408F0, 0x00559520, 0x00559A10 bind this name here; the action lists of the NUISystem components
//   are std::list<CCountedPointer<NUISystem::CAction> > (Ego_r.pdb). Was the stand-in CRetailList_CountedPointer::clear with a local CCountedPointer.
// Form: explicit instantiation of the shared stlport/fable_containers.h template over engine/CCountedPointer.h, as the landed 0x009C6CC0.
#define FABLE_RETAIL_STLP_LIST
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
namespace NUISystem { class CAction; }
template void std::_List_base<CCountedPointer<NUISystem::CAction>, std::allocator<CCountedPointer<NUISystem::CAction> > >::clear();
