// CMovableResource::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Leaf: ??_GCMovableResource@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D5110, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CMovableResource::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// The compiler-generated deleting destructor for an empty inline `virtual ~CMovableResource() {}`: it
// restores the class's vtable (0x0129B860, named through rtti-vtables.tsv), frees the object when
// the flag's bit 0 is set (operator delete @ 0x00BFE9BC, landed-trusted) and returns `this`. The
// inline destructor is re-emitted in every translation unit that needs it, which is why 72
// byte-identical copies exist; this file is the copy at this address.
class CMovableResource { public:
    virtual ~CMovableResource() { }
    virtual void RelocateData(long, void *, void *, long) = 0;                                 // slot 1
    virtual bool CanRelocateData(long) const;                                                  // slot 2  0x009D50F0
    virtual unsigned long Verify() const;                                                      // slot 3  0x009D5100
public:
    CMovableResource();
};

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
CMovableResource::CMovableResource() { }   // the definition writes the table
