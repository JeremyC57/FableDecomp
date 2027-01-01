// C3DMeshObject::C3DMeshObject() -- base CBase_0099a2d0(), this vtable, then 3 members zeroed
// Leaf: ??0C3DMeshObject@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C31E0, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClass::CBaseClass ; xor eax,eax ; mov dword ptr [esi],offset C3DMeshObject::`vftable' ; mov [esi+0x8],eax ; mov [esi+0xc],eax ; mov [esi+0x40],eax ; mov eax,esi ; pop esi ; ret
// Default constructor: base CBaseClass() @ 0x0099A2D0, this class's vtable (0x01239860, named
// through rtti-vtables.tsv), then Mesh (+0x8, +0xc) and InversePositionMatrixSetup (+0x40)
// are zeroed from one cleared register. The vtable store comes BEFORE the stores only when the zeroed
// members belong to an embedded member object whose inline constructor is inlined here (a plain
// init list or body assignment sinks the vtable store below them). Here that is the Mesh pointer.
// Option S thin row (owner ruling 2026-11-24): an inline member of the class, which Ego_r.pdb has in tc_graphic_appearance.obj beside ~C3DMeshObject and the deleting
//   destructor. The landed unit 0x004BC800 of that file (CTCGraphicAppearance::GetPositionMatrix) emits all three as pick-any COMDATs whose bytes and relocations
//   equal retail's (0x004C31E0, 0x004C3200, 0x004C3250); it is included below with no code of its own, and compiled with that unit's catalog flags.
//   The row's own class model, which left the destructor out, is gone with it.
#include "../src/compiled/00/4b/NGraphicAppearanceCTCGraphicAppearance_GetPositionMatrix_004bc800.cpp"
