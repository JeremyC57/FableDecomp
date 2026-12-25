// Leaf: ??_GCAmbientEmitterVisitor@@UAEPAXI@Z
// Naming (kit R1_VISITORS, 2026-12-24): the self was ??_GCVtable_012b50c4@@UAEPAXI@Z.
// CAmbientEmitterVisitor::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C36700, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CAmbientEmitterVisitor::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// The compiler-generated deleting destructor for an empty inline `virtual ~CAmbientEmitterVisitor() {}`: it
// restores the class's vtable (0x012B50C4, named through rtti-vtables.tsv), frees the object when
// the flag's bit 0 is set (operator delete @ 0x00BFE9BC, landed-trusted) and returns `this`. The
// inline destructor is re-emitted in every translation unit that needs it, which is why 72
// byte-identical copies exist; this file is the copy at this address.
#include "libpk/CAmbientEmitterVisitors.h"

// Fidelity: scaffolding, not retail: an explicit call of the inline destructor of CAmbientEmitterUpdateVisitor stores the base table, so this object emits that table and this row's leaf. File-local; never called.
namespace {
void EmitVisitorDestructor(CAmbientEmitterUpdateVisitor* visitor)
{
    visitor->CAmbientEmitterUpdateVisitor::~CAmbientEmitterUpdateVisitor();
}
}
