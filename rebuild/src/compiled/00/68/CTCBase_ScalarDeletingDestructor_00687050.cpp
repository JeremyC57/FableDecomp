// Leaf: ??_GCTCBase@@UAEPAXI@Z
// CTCBase::`scalar deleting destructor'(unsigned int) -- empty virtual destructor over CBase_0099a300::~CBase_0099a300, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00687050, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov dword ptr [esi],offset CTCBase::`vftable' ; call CBase_0099a300::~CBase_0099a300 ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Compiler-generated deleting destructor for an empty inline `virtual ~CTCBase() {}`: installs this
// class's vtable (0x0125BE0C, rtti-vtables.tsv), runs the base destructor @ 0x0099A300 (its
// manifest label is kept only when unique) and frees the object when bit 0 of the flag is set
// (operator delete @ 0x00BFE9BC, landed-trusted). Re-emitted per translation unit; this file is the
// copy at this address. One of 9 bodies of this shape.
// TU (GEN5, 2026-12-22, kit GEN_NONCOPY_1): the unit of ~CTCBase (0x00686830) stores the vftable and emits this pick-any COMDAT with the same 36 bytes; the unit is included with no code of its own
//   (Option S). The local model and its MakeOne helper went: they emitted an implicit default constructor of CTCBase that differed from the landed units' (retail has only CTCBase(CThing&), 0x00686800).
#include "../src/compiled/00/68/CTCBase_CTCBase_00686830.cpp"
