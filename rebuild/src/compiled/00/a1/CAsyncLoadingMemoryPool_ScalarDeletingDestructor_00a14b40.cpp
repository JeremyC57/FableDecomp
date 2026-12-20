// Leaf: ??_GCAsyncLoadingMemoryPool@@UAEPAXI@Z
// CAsyncLoadingMemoryPool::`scalar deleting destructor'(unsigned int) -- empty virtual destructor over CBase_00a02db0::~CBase_00a02db0, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A14B40, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov dword ptr [esi],offset CAsyncLoadingMemoryPool::`vftable' ; call CBase_00a02db0::~CBase_00a02db0 ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Compiler-generated deleting destructor for an empty inline `virtual ~CAsyncLoadingMemoryPool() {}`: installs this
// class's vtable (0x0129CA6C, rtti-vtables.tsv), runs the base destructor @ 0x00A02DB0 (its
// manifest label is kept only when unique) and frees the object when bit 0 of the flag is set
// (operator delete @ 0x00BFE9BC, landed-trusted). Re-emitted per translation unit; this file is the
// copy at this address. One of 9 bodies of this shape.
struct CBase_00a02db0 {
    virtual void v00();
    ~CBase_00a02db0();                          // 0x00A02DB0
};

struct CAsyncLoadingMemoryPool : CBase_00a02db0 {
    virtual ~CAsyncLoadingMemoryPool() { }
};

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new CAsyncLoadingMemoryPool;
}
}