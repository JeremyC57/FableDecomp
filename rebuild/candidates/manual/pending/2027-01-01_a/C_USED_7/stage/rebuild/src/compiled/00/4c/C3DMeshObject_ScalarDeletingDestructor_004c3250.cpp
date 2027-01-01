// Leaf: ??_GC3DMeshObject@@UAEPAXI@Z
// C3DMeshObject::`scalar deleting destructor'(unsigned int) -- release the Mesh counted pointer, CBaseClass::~CBaseClass, free on bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C3250, oracle length 87 bytes.
// Callees: CBaseClass::~CBaseClass @ 0x0099A2E0, operator delete @ 0x00BFE9BC (both landed-trusted).
// Vtable 0x01239860 = C3DMeshObject, slot 0 of that vtable is this function (rtti-vtables.tsv).
//
// Retail bytes:  push esi ; mov esi,ecx ; mov [esi],offset C3DMeshObject::`vftable' ; mov eax,[esi+0Ch] ; test eax,eax ; je N ;
//                dec dword ptr [eax] ; mov eax,[esi+0Ch] ; cmp dword ptr [eax],0 ; jne N ; mov ecx,[eax+8] ; call [eax+4] ;
//                mov eax,[esi+0Ch] ; push eax ; call operator delete ; add esp,4 ; N: mov ecx,esi ; mov dword ptr [esi+8],0 ;
//                mov dword ptr [esi+0Ch],0 ; call CBaseClass::~CBaseClass ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ;
//                add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// PDB layout (struct_layouts_egor.tsv, C3DMeshObject = 120 bytes): +4 MeshInfo (raw pointer, untouched),
// +8 Mesh = CCountedPointer<C3DMeshStats const> {object +8, count block +0xC}. The empty virtual
// destructor restores the vtable, runs Mesh's inline ~CCountedPointer (decrement the shared block,
// destroy + delete at zero, null both fields), then CBaseClass::~CBaseClass; the deleting flavour frees `this`
// when bit 0 of the flag is set.
// Option S thin row (owner ruling 2026-11-24): Ego_r.pdb has this function in tc_graphic_appearance.obj beside the constructor 0x004C31E0 and the destructor 0x004C3200.
//   The landed unit 0x004BC800 of that file (CTCGraphicAppearance::GetPositionMatrix) emits all three as pick-any COMDATs whose bytes and relocations equal
//   retail's; it is included below with no code of its own, and compiled with that unit's catalog flags.
#include "../src/compiled/00/4b/NGraphicAppearanceCTCGraphicAppearance_GetPositionMatrix_004bc800.cpp"
