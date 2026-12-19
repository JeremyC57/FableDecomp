// CVillageTaskBase::CVillageTaskBase() -- base CBaseObject() then this class's vtable
// Leaf: ??0CVillageTaskBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00658301, 18 bytes: push esi ; mov esi,ecx ; call CBaseObject::CBaseObject (0x0099A380) ;
//   mov dword ptr [esi],offset CVillageTaskBase::`vftable' (0x0125A830) ; mov eax,esi ; pop esi ; ret
// Selection fix (kit LF2_CRATE_1, rule "A caller copy identical to a NODUPLICATES home"; thin-row form of the landed 0x0097C740):
//   retail has no call or address reference to 0x00658301 in .text (rel32 and absolute scan). It is the unreferenced pick-any copy of
//   the inline constructor (engine/CVillageTaskBase.h, FABLE_RETAIL_CARRY_CRATE_CTOR_PASS33) that a caller unit emitted. It directly
//   follows ??_GCVillageTaskBase 0x006582DF (ends at 0x00658300), the copy the same caller unit reaches through its vtable.
//   The CVillageTaskCarryCrate constructor 0x0065EF94 inlines this constructor and its unit emits the comdat_cmp IDENTICAL copy, so this
//   row is that unit, included below with no change. A constructor's address cannot be taken and the class is abstract, so the
//   0x008C3510 address-taking helper does not apply. This replaces the old standalone definition on a local CVillageTaskBase model,
//   whose strong copy clashed with the inline one (LNK2005).
#include "../src/compiled/00/65/CVillageTaskCarryCrate_CVillageTaskCarryCrate_0065ef94.cpp"
