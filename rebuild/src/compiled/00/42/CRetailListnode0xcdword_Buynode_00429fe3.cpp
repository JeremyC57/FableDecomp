//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CRetailList_node0xc_dword::_M_create_node(const long&) -- malloc a 0xc-byte node and placement-copy the dword value at +0x8
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00429FE3, oracle length 26 bytes.
//   Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//   13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//   
//   Retail bytes:  push 0xc ; call malloc ; pop ecx ; lea ecx,[eax+0x8] ; test ecx,ecx ; je S ; mov edx,[esp+4] ; mov edx,[edx] ; mov [ecx],edx ; S: ret 4
//   Retail std::list node factory for a 4-byte scalar value: one malloc'd node (malloc @
//   0x00BFEA0E) whose value at +0x8 is placement-copied (hence the null test on the value
//   address); the node (malloc's result, still in eax) is returned. `this` (the list) is unused.
//   One of 10 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/00429fe3 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// std::list<long> original STLport owner used by the trade inventories.
// Leaf: ?_M_create_node@?$list@JV?$allocator@J@std@@@std@@IAEPAU?$_List_node@J@2@ABJ@Z
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace std {
template _List_node<long>* list<long>::_M_create_node(const long&);
}
