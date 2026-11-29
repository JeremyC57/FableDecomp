#pragma optimize("s",on)
// Leaf: ?Alloc@CTCOpinionSource@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCOpinionSource::Alloc(CThing&) -- factory: new CTCOpinionSource(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D3FD0, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x8c ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCOpinionSource::CTCOpinionSource ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCOpinionSource) = 0x8c bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x00771360 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;

class CTCBase;
class CTCOpinionSource { public:
    unsigned char _body[0x8c];       // sizeof(CTCOpinionSource) = 0x8c
    CTCOpinionSource(CThing& owner);                   // 0x00771360 (NF500: the constructor's own self ??0CTCOpinionSource@@QAE@AAVCThing@@@Z; was CThing*)
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF500 (alloc500): the PDB static member
};

CTCBase* __fastcall CTCOpinionSource::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCOpinionSource(owner);
}
// Naming (NF500 alloc500): CTCOpinionSource_Alloc -> the PDB static member CTCOpinionSource::Alloc(CThing&) returning CTCBase*; the constructor declaration takes the constructor's own self ??0CTCOpinionSource@@QAE@AAVCThing@@@Z (NF500); the call keeps its bytes.
