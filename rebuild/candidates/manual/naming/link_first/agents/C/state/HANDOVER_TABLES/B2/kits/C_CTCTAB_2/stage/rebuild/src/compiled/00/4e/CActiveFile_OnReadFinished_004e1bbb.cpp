// std::_List_base<CCountedPointer<NEntityEvents::CEventBase> >::~_List_base() -- STLport 4.6: clear the list out of line (0x004DFB5E), then free the head node
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@V?$allocator@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1BBB, 23 bytes, thiscall, compiled for size.
// Identity: the deleting destructor of CTCEntityEvents 0x004E4913 calls it for the member Events, list<CCountedPointer<NEntityEvents::CEventBase> > (Ego_r.pdb). The other caller, 0x004E34E7
//   (no row yet), is `jmp 0x004E1BBB`: list's own destructor in a file compiled for size. The name is STLport's; the PDB builds use Dinkumware, which has no _List_base.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NEntityEvents { class CEventBase; }
#pragma optimize("s", on)
template std::_List_base<CCountedPointer<NEntityEvents::CEventBase>, std::allocator<CCountedPointer<NEntityEvents::CEventBase> > >::~_List_base();
