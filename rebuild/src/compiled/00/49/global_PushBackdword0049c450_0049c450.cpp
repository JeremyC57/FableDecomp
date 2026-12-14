// CRetailVector_dword::push_back(const long&) -- store at `last` when there is room, else InsertGrow @ 0x0049C370 for one element
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049C450, oracle length 50 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[ecx+4] ; cmp eax,[ecx+8] ; je G ; test eax,eax ; je S ; mov edx,[esp+4] ; mov edx,[edx] ; mov [eax],edx ; S: add dword ptr [ecx+4],4 ; ret 4 ; G: push 1 ; push 1 ; lea edx,[esp+0Ch] ; push edx ; mov edx,[esp+10h] ; push edx ; push eax ; call InsertGrow ; ret 4
// Retail vector push_back for 4-byte scalar elements {first, last, end}: with spare capacity the
// value is placement-copied at `last` (hence the null test) and `last` advances; when full, the
// reallocating insert @ 0x0049C370 is called for one element with `noTail` set, its third
// argument the address of a 1-byte empty-tag temporary homed in the dead argument slot. `this`
// stays in ecx for the call. One of 13 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0078891d/respell/0049c450 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?push_back@?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@QAEXABQBVCThing@@@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
class CThing;
typedef std::vector<const CThing*> Things;
template void Things::push_back(const CThing* const&);
