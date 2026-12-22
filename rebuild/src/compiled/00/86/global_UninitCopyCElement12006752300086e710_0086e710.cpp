// Leaf: ??$__uninitialized_copy@PAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@PAV1@@std@@YIPAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@PAV1@00ABU__false_type@0@@Z
// CArray<CRandomAppearanceMorph::CBodyPartMesh> * std::__uninitialized_copy<CArray<CRandomAppearanceMorph::CBodyPartMesh> *, CArray<CRandomAppearanceMorph::CBodyPartMesh> *>(CArra... -- placement-copy [first, last) to dest (12-byte elements, copy ctor @ 0x00675230)
//   Was the stand-in label: _Uninit_copy<CElement12_00675230*> -- placement-copy [first, last) to dest (12-byte elements, copy ctor @ 0x00675230)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086E710, oracle length 46 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push esi ; mov ebx,edx ; mov esi,ecx ; cmp esi,ebx ; push edi ; mov edi,[esp+10h] ; je E ; L: test edi,edi ; je S ; push esi ; mov ecx,edi ; call CElement12_00675230::CElement12_00675230(const CElement12_00675230&) ; S: add esi,12 ; add edi,12 ; cmp esi,ebx ; jne L ; E: mov eax,edi ; pop edi ; pop esi ; pop ebx ; ret 8
// Retail std::vector helper (Dinkumware `_Uninit_copy`, __fastcall: first in ecx, last in edx,
// dest on the stack): copy-constructs every element in place with placement new (hence the null
// test on the destination) through the out-of-line copy constructor @ 0x00675230 and returns
// the advanced destination. `ret 8` pops dest and the unused allocator argument. The element
// type is named from the copy constructor's label when unique. One of 12 bodies.
// TU: VC7.1 emits ??$__uninitialized_copy@PAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@PAV1@@std@@YIPAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@PAV1@00ABU__false_type@0@@Z as a pick-any COMDAT in the landed row 0x0086EB70 (stdvectorCArrayCRandomAppearanceMorphCBodyPartMesh_Minsertoverflow_0086eb70.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/86/stdvectorCArrayCRandomAppearanceMorphCBodyPartMesh_Minsertoverflow_0086eb70.cpp"
