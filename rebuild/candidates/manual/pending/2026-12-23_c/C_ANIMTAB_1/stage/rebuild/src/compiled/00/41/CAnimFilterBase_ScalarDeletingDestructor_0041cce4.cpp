// Leaf: ??_GCAnimFilterBase@@UAEPAXI@Z
// CAnimFilterBase::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0041CCE4, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CAnimFilterBase::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// The compiler-generated deleting destructor for an empty inline `virtual ~CAnimFilterBase() {}`: it
// restores the class's vtable (0x0122FFCC, named through rtti-vtables.tsv), frees the object when
// the flag's bit 0 is set (operator delete @ 0x00BFE9BC, landed-trusted) and returns `this`. The
// inline destructor is re-emitted in every translation unit that needs it, which is why 15
// byte-identical copies exist; this file is the copy at this address.
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CAnimFilterBase.h"

namespace {
class __declspec(novtable) CFilterScaffold : public CAnimFilterBase { public: CFilterScaffold(); };
CFilterScaffold::CFilterScaffold() { }   // Fidelity: scaffolding, not retail; the base is abstract: a constructor of a derived class makes the compiler write the base's table and deleting destructor
}
