// std::_List_base::clear of the list of console command lines -- every node's value destroyed through its virtual destructor, the node freed, the end node linked to itself
// Leaf: ?clear@?$_List_base@VCConsoleCommandLine@@V?$allocator@VCConsoleCommandLine@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EE7B0, oracle length 58 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; mov ebx,ecx ; mov eax,[ebx] ; push esi ; mov esi,[eax] ; cmp esi,eax ; je E ; push edi ; L: mov edi,esi ; mov eax,[edi+0x8] ; mov esi,[esi] ; lea ecx,[edi+0x8] ; push 0 ; call [eax] ; push edi ; call free ; mov eax,[ebx] ; add esp,4 ; cmp esi,eax ; jne L ; pop edi ; E: mov eax,[ebx] ; mov [eax],eax ; mov ebx,[ebx] ; mov [ebx+4],ebx ; pop ebx ; ret
// STLport-style list::clear for values with a virtual destructor: walks from head->next to the
// head (re-read from `this` each iteration), advancing the cursor before the old node's value
// is destroyed through vtable slot 0 (the scalar deleting destructor called with flag 0: an
// explicit destructor call) and the node freed (free @ 0x00BFEA14, no null test), then links
// the head to itself. The manifest label (`CGuiControlTreePane::SortTreeRecursively`) is
// propagated across 9 identical bodies; the list is named descriptively.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CConsoleCommandLine.h"
template void std::_List_base<CConsoleCommandLine, std::allocator<CConsoleCommandLine> >::clear();
