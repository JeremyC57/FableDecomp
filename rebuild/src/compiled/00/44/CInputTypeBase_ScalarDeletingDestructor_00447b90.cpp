// CInputTypeBase::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00447B90, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CInputTypeBase::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// The compiler-generated deleting destructor for an empty inline `virtual ~CInputTypeBase() {}`: it
// restores the class's vtable (0x01231784, named through rtti-vtables.tsv), frees the object when
// the flag's bit 0 is set (operator delete @ 0x00BFE9BC, landed-trusted) and returns `this`. The
// inline destructor is re-emitted in every translation unit that needs it, which is why 94
// byte-identical copies exist; this file is the copy at this address.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
//   unit that constructs the object; this helper is that construction, nothing more.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00446ef0/respell/00447b90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??_GCInputTypeMouseWheelMovementDownEvent@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseWheelMovementDownEvent.h"
#include <new>
namespace {
// Referencing the ordinary compiler-generated copy constructor emits the
// complete eight-slot derived vtable and its selectable scalar deleting thunk.
static void CopyEvent(void* destination,const CInputTypeMouseWheelMovementDownEvent& original)
{
    new (destination) CInputTypeMouseWheelMovementDownEvent(original);
}
typedef void (*Copy)(void*,const CInputTypeMouseWheelMovementDownEvent&);
static Copy const& copy = &CopyEvent;
}
