// std::list<CCountedPointer<NUISystem::CAction> >::`scalar deleting destructor'(unsigned int flags) -- clear the nodes, free the head node, then free the list when bit 0 is set
// Leaf: ??_G?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005359A0, 45 bytes, `ret 4`. Name: the three PDBs. Was ??_GCActionList@@, a local class.
// Callees: _List_base::clear 0x005356A0 (declared only: Fable.exe calls it), free 0x00BFEA14 (the head node), operator delete 0x00BFE9BC.
// Label correction: catalogued as "EventList_RemoveAndCleanup". The interface classes keep such lists by pointer (CHoverable::PActionsOnHovered); ~CDraggableInto 0x00559040 and
//   ~CDraggable 0x0055ABA0 have the same `delete` expanded.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NUISystem { class CAction; }

void DeleteActionList(std::list<CCountedPointer<NUISystem::CAction> >* list)   // a `delete` site makes the compiler write the function
{
    delete list;
}
