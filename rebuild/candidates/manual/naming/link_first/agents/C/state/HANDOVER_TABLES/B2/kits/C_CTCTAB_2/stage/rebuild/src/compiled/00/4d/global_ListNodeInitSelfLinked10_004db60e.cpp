// std::_List_base<CCountedPointer<NEntityEvents::CEventBase> >::_List_base(const allocator&) -- STLport 4.6: allocate the head node and link it to itself
// Leaf: ??0?$_List_base@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@V?$allocator@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB60E, 27 bytes, `ret 4`, compiled for size.
// Identity: the constructor of CTCEntityEvents 0x004E3CD7 calls it for its member Events, list<CCountedPointer<NEntityEvents::CEventBase> > (Ego_r.pdb); the node has 0x10 bytes (8 + 8).
//   The other caller, 0x004E34D5 (no row yet), is list's own constructor, which only passes the allocator on: so this one is the base's. The name is STLport's; the PDB builds use Dinkumware, which has no _List_base.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NEntityEvents { class CEventBase; }
#pragma optimize("s", on)
template std::_List_base<CCountedPointer<NEntityEvents::CEventBase>, std::allocator<CCountedPointer<NEntityEvents::CEventBase> > >::_List_base(const std::allocator<CCountedPointer<NEntityEvents::CEventBase> >&);
