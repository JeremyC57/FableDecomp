// std::_List_base<CAnimInit>::_List_base(const allocator&) -- STLport 4.6: allocate the head node and link it to itself
// Leaf: ??0?$_List_base@VCAnimInit@@V?$allocator@VCAnimInit@@@std@@@std@@QAE@ABV?$allocator@VCAnimInit@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB674, 27 bytes, `ret 4`, compiled for size.
// Identity: the constructor of CTCAnimatingObject 0x004DE839 calls it for its member QueuedAnims, list<CAnimInit> (Ego_r.pdb); the node has 0x34 bytes (8 + 0x2C).
//   The other caller, 0x004DD050 (no row yet), is list's own constructor, which only passes the allocator on: so this one is the base's. The name is STLport's; the PDB builds use Dinkumware, which has no _List_base.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANIMINIT_CTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimInit.h"
#pragma optimize("s", on)
template std::_List_base<CAnimInit, std::allocator<CAnimInit> >::_List_base(const std::allocator<CAnimInit>&);
