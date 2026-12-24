#pragma optimize("s",on)
// CTCInventoryTrade::Alloc(CThing&) -- factory: new CTCInventoryTrade(owner)
// Leaf: ?Alloc@CTCInventoryTrade@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: Ego_r.pdb 0x004F1403 / FableWin.pdb 0x01B9C444 (public static, returns CTCBase*, takes CThing&).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D3075, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x230 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCInventoryTrade::CTCInventoryTrade ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCInventoryTrade) = 0x230 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x0059EB0C on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape. sizeof is modelled by an opaque body.
class CTCBase;
class CThing;
class CTCInventoryTrade { public:
    static CTCBase* __fastcall Alloc(CThing& thing);
    unsigned char _body[0x230];                          // members: the constructor row 0x0059EB0C
    CTCInventoryTrade(CThing& thing);                    // 0x0059EB0C
};
CTCBase* __fastcall CTCInventoryTrade::Alloc(CThing& thing)
{
    return (CTCBase*)new CTCInventoryTrade(thing);
}
