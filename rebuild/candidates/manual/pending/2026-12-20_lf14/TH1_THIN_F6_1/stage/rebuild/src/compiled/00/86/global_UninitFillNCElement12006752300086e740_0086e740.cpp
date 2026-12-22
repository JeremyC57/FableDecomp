// Leaf: ??$uninitialized_fill_n@PAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@IV1@@std@@YIPAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@PAV1@IABV1@@Z
// CArray<CRandomAppearanceMorph::CBodyPartMesh> * std::uninitialized_fill_n<CArray<CRandomAppearanceMorph::CBodyPartMesh> *, unsigned int, CArray<CRandomAppearanceMorph::CBodyPart... -- placement-copy `count` copies of value from first (12-byte elements, copy ctor @ 0x00675230), return the advanced pointer
//   Was the stand-in label: _Uninit_fill_n<CElement12_00675230*> -- placement-copy `count` copies of value from first (12-byte elements, copy ctor @ 0x00675230), return the advanced pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086E740, oracle length 42 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  test edx,edx ; push esi ; mov esi,ecx ; jbe E ; push edi ; mov edi,edx ; L: test esi,esi ; je S ; push [value] ; mov ecx,esi ; call CElement12_00675230::CElement12_00675230(const CElement12_00675230&) ; S: add esi,0xc ; dec edi ; jne L ; pop edi ; E: mov eax,esi ; pop esi ; ret 4
// Retail std::vector helper (Dinkumware `_Uninit_fill_n`, __fastcall: first in ecx, count in edx,
// the value reference on the stack): copy-constructs `count` elements in place with
// placement new (hence the null test on the destination) through the out-of-line copy
// constructor @ 0x00675230 and returns the advanced destination. `ret 4` pops the value
// reference. The element type is named from the copy constructor's label when
// unique. One of 12 bodies.
// TU: VC7.1 emits ??$uninitialized_fill_n@PAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@IV1@@std@@YIPAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@PAV1@IABV1@@Z as a pick-any COMDAT in the landed row 0x0086ECA0 (stdvectorCArrayCRandomAppearanceMorphCBodyPartMesh_Mfillinsert_0086eca0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/86/stdvectorCArrayCRandomAppearanceMorphCBodyPartMesh_Mfillinsert_0086eca0.cpp"
