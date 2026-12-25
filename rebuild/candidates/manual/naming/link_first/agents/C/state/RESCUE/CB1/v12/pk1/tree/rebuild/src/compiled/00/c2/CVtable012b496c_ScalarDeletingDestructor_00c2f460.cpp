// Leaf: ??_GCVtable_012b496c@@UAEPAXI@Z
// CVtable_012b496c::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2F460, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CVtable_012b496c::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// The compiler-generated deleting destructor for an empty inline `virtual ~CVtable_012b496c() {}`: it
// restores the class's vtable (0x012B496C, named through rtti-vtables.tsv), frees the object when
// the flag's bit 0 is set (operator delete @ 0x00BFE9BC, landed-trusted) and returns `this`. The
// inline destructor is re-emitted in every translation unit that needs it, which is why 94
// byte-identical copies exist; this file is the copy at this address.
#include "libpk/CTransferVisitors.h"

// Fidelity: scaffolding, not retail: an explicit call of the inline destructor of CUnprovenTransferVisitor_00C2EDC0 stores the base table, so this object emits that table and this row's leaf. File-local; never called.
namespace {
void EmitVisitorDestructor(CUnprovenTransferVisitor_00C2EDC0* visitor)
{
    visitor->CUnprovenTransferVisitor_00C2EDC0::~CUnprovenTransferVisitor_00C2EDC0();
}
}
