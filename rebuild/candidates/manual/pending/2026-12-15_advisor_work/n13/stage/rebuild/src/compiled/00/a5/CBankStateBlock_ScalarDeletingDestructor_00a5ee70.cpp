// CStreamingFontBankStateBlock::`scalar deleting destructor'(unsigned int) -- the implicit destructor of a CBankStateBlock subclass with no destructor work of its own
// Leaf: ??_GCStreamingFontBankStateBlock@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5EE70, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CBankStateBlock::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// The compiler-generated deleting destructor for an empty inline `virtual ~CBankStateBlock() {}`: it
// restores the class's vtable (0x0129C82C, named through rtti-vtables.tsv), frees the object when
// the flag's bit 0 is set (operator delete @ 0x00BFE9BC, landed-trusted) and returns `this`. The
// inline destructor is re-emitted in every translation unit that needs it, which is why 94
// byte-identical copies exist; this file is the copy at this address.
class CBankStateBlock { public:
    virtual ~CBankStateBlock() { }
};

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
// Naming kit n13: the class is CStreamingFontBankStateBlock. Retail RTTI puts this function in slot 0 of vftable 0x0129D594, .?AVCStreamingFontBankStateBlock@@ : CBankStateBlock
// (rebuild/manifest/rtti-vtables.tsv; ghidra_out/labels_rtti_port_dtors.tsv). Retail has no ICF, so each subclass has its own deleting
// destructor; the subclass destructor's own vftable store is dead (the base destructor stores CBankStateBlock's 0x0129C82C right after)
// and VC7.1 drops it, which is why the body reads like the base one. The row spelt it ??_GCBankStateBlock@@UAEPAXI@Z, CBankStateBlock's own
// (0x009FCCA0). Members are left out: the deleting destructor does not read them.
class CStreamingFontBankStateBlock : public CBankStateBlock { };

void* MakeOne()
{
    return new CStreamingFontBankStateBlock;
}