// NCameraModes::CStringAndCage::`scalar deleting destructor'(unsigned int) -- ~CStringAndCageBase expanded (store of its table, call of NCameraModes::CBase::~CBase), free for flag bit 0
// Leaf: ??_GCStringAndCage@NCameraModes@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069E6B0, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov dword ptr [esi],offset CStringAndCageBase::`vftable' ; call NCameraModes::CBase::~CBase ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Compiler-generated deleting destructor, slot 0 of the table of CStringAndCage (0x0125C404). The store of that table falls away; the one that stays is the
// base class's table 0x0125C37C, from the expanded ~CStringAndCageBase. Then it runs the destructor @ 0x0056E0E0 (its
// manifest label is kept only when unique) and frees the object when bit 0 of the flag is set
// (operator delete @ 0x00BFE9BC, landed-trusted). Re-emitted per translation unit; this file is the
// copy at this address. One of 12 bodies of this shape.
// TU: thin row of 0x0069DE30, whose object makes this function. No code of its own.
#include "../src/compiled/00/69/NCameraModesCStringAndCage_CStringAndCage_0069de30.cpp"
