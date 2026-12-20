// CSubComponentBase::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084FC20, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CSubComponentBase::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// The compiler-generated deleting destructor for an empty inline `virtual ~CSubComponentBase() {}`: it
// restores the class's vtable (0x012758F4, named through rtti-vtables.tsv), frees the object when
// the flag's bit 0 is set (operator delete @ 0x00BFE9BC, landed-trusted) and returns `this`. The
// inline destructor is re-emitted in every translation unit that needs it, which is why 72
// byte-identical copies exist; this file is the copy at this address.
// Leaf: ??_GCSubComponentBase@NCameraModes@@UAEPAXI@Z
// Plan 3 kit S2_01: NCameraModes::CSubComponentBase, the RTTI class at vftable 0x012758F4 (.?AVCSubComponentBase@NCameraModes@@), which
//   engine/NCameraModes_CBase.h forward-declares (no shared header defines it); was a global stand-in of the same name.
namespace NCameraModes {
struct CSubComponentBase {
    virtual ~CSubComponentBase() { }
};
}

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new NCameraModes::CSubComponentBase;
}
}