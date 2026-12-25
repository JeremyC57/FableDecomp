// NUISystem::CParticleEffect::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18, jump to the deleting destructor 0x005440B0
// Leaf: ??_ECParticleEffect@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x005440A0, 8 bytes: `sub ecx,18h ; jmp 0x005440B0`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CParticleEffect's CActionParam vtable 0x01247330 at +0x18 (rtti-vtables.tsv, RTTI .?AVCParticleEffect@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x005440B0 is slot 0 of the primary vtable 0x0124735C, the class's ??_G. VC7.1 names
//   the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4,
//   WBI@ = 24); objdump -t of this object shows the leaf.
// Callees: ??_GCParticleEffect@NUISystem@@UAEPAXI@Z 0x005440B0 (bound as its ??_E alias).
// Header: engine/NUISystem_CParticleEffect.h.
// Twin: 0x00544090 is the other adjustor thunk of the same vtable set (same TU).
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x00544010 ??0CParticleEffect@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCParticleEffect_CParticleEffect_00544010.cpp"
