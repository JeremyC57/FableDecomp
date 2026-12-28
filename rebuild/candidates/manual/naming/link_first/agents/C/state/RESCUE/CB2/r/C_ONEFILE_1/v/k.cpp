// std::_List_base<CCountedPointer<NUISystem::CAction> >::clear() -- release every node's counted pointer, free the node, then link the head to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005356A0, 89 bytes. Callees: operator delete 0x00BFE9BC (the count block), free 0x00BFEA14 (the node), slot +4 of the count block.
// Name (one source, the callers): ~CSlider 0x0054B360 and 0x005408F0 call this address as clear of a list of CCountedPointer<CAction>, as do eleven more rows, all with this element type. The PDBs have the
//   function as list<..>::clear, from the debug form of STLport's list; in the form that Fable.exe has, clear is a member of _List_base (STLport 4.6, stl/_list.h).
//   Was ?clear@CRetailList_CountedPointer@@QAEXXZ, a local class that fourteen functions of this shape had.
// CAction is only named here: the counted pointer releases it through the function in its count block.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_CACTION_DTOR_SIZE_BODY   // the unused copies of ~CCountedPointer 0x00429B72 and ReleaseData 0x00429160 as in Fable.exe
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NUISystem { class CAction; }

template void std::_List_base<CCountedPointer<NUISystem::CAction>, std::allocator<CCountedPointer<NUISystem::CAction> > >::clear();
