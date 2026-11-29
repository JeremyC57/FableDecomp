#pragma optimize("s",on)
// Leaf: ?Alloc@CTCQuestCompletionUI@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCQuestCompletionUI::Alloc(CThing&) -- factory: new CTCQuestCompletionUI(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D62ED, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0xd8 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCQuestCompletionUI::CTCQuestCompletionUI ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCQuestCompletionUI) = 0xd8 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x005E4030 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
// Naming (NF455, r454b): the callee 0x005E4030 is ??0CTCQuestCompletionUI@@QAE@AAVCThing@@@Z (both PDB name sets; was ??0CTCQuestCompletionUI@@QAE@PAVCThing@@@Z), so it takes `*owner`: same bytes.
class CThing;

class CTCBase;
class CTCQuestCompletionUI { public:
    unsigned char _body[0xd8];       // sizeof(CTCQuestCompletionUI) = 0xd8
    CTCQuestCompletionUI(CThing& owner);                   // 0x005E4030
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCQuestCompletionUI::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCQuestCompletionUI(*((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCQuestCompletionUI_Alloc -> the PDB static member CTCQuestCompletionUI::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
