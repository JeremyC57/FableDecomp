// public: CTimeAppearanceFadeDef & __thiscall CTimeAppearanceFadeDef::operator=(CTimeAppearanceFadeDef const &)
// Leaf: ??4CTimeAppearanceFadeDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0750.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s",on)
// CBase_00431f10_Derived_004e0750::operator=(const CBase_00431f10_Derived_004e0750&) -- CBase_00431f10::operator= @ 0x00431F10, then 4 members copied in declaration order
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E0750, oracle length 45 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,[esp+0Ch] ; push edi ; mov esi,ecx ; call CBase_00431f10::operator= ; mov eax,[edi+0x28] ; mov [esi+0x28],eax ; mov eax,[edi+0x2c] ; mov [esi+0x2c],eax ; mov eax,[edi+0x30] ; mov [esi+0x30],eax ; mov eax,[edi+0x34] ; mov [esi+0x34],eax ; pop edi ; mov eax,esi ; pop esi ; ret 4
// Copy-assignment of a class derived from CBase_00431f10 (whose own operator= @ 0x00431F10 is out of
// line): the base assignment runs first, then this class's 4 trailing members are copied in
// declaration order and `this` is returned. Member types are not recoverable beyond their sizes
// (`long` / `unsigned char`). The manifest label (`CThingBuildingDef::operator=`) is propagated;
// the class is named by its base. One of 14 bodies of this shape.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTIMEAPPEARANCEFADEDEF_VIRTUAL_MODEL
#include "engine/CTimeAppearanceFadeDef.h"

// The compiler writes this operator= itself (as in the PDBs); the call below makes it emit the function.
void EmitAssign_004e0750(CTimeAppearanceFadeDef* to, const CTimeAppearanceFadeDef* from) { *to = *from; }   // not part of the retail body
