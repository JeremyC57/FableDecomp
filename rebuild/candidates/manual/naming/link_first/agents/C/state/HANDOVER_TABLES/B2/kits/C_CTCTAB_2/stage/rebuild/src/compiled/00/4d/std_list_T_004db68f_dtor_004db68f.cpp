// std::_List_base<CAnimInit>::~_List_base() -- STLport 4.6: clear the list out of line (0x004DA3E7), then free the head node
// Leaf: ??1?$_List_base@VCAnimInit@@V?$allocator@VCAnimInit@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB68F, 23 bytes, thiscall, compiled for size.
// Identity: the deleting destructor of CTCAnimatingObject 0x004E0C3B calls it for the member QueuedAnims, list<CAnimInit> (Ego_r.pdb). The other caller, 0x004DD062
//   (no row yet), is `jmp 0x004DB68F`: list's own destructor in a file compiled for size. The name is STLport's; the PDB builds use Dinkumware, which has no _List_base.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CANIMINIT_CTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimInit.h"
#pragma optimize("s", on)
template std::_List_base<CAnimInit, std::allocator<CAnimInit> >::~_List_base();
