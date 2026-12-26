// CMovableResource::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Leaf: ??_GCMovableResource@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDF720, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CMovableResource::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// The compiler-generated deleting destructor for an empty inline `virtual ~CMovableResource() {}`: it
// restores the class's vtable (0x0129B860, named through rtti-vtables.tsv), frees the object when
// the flag's bit 0 is set (operator delete @ 0x00BFE9BC, landed-trusted) and returns `this`. The
// inline destructor is re-emitted in every translation unit that needs it, which is why 94
// byte-identical copies exist; this file is the copy at this address.
#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CMovableResource.h"

// Scaffolding, not retail: CMovableResource is abstract, so the unit makes an object of a derived class of its own. The implicit ??_G of that
// class names the base's class table, and with it VC7.1 writes the base's deleting destructor.
namespace {
class __declspec(novtable) CAnyResource : public CMovableResource {
    virtual void RelocateData(long, void*, void*, long) { }
};
void* MakeOne()   // Fidelity: scaffolding, not retail; makes the compiler write the function
{
    return new CAnyResource;
}
}
