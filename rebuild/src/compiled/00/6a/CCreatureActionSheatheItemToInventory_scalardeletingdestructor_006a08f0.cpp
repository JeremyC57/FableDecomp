// CCreatureAction_SheatheItemToInventory::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the
//   implicit ~CCreatureAction_SheatheItemToInventory (PFollowUpAction's CCountedPointer release, inline, then ~CCreatureActionBase), then
//   operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCCreatureAction_SheatheItemToInventory@@UAEPAXI@Z
// Agent DEF9 (2026-12-06, run sheatheG; NAME_FIXES_QUEUE PRIORITY def11): the self is Ego_d's ??_GCCreatureAction_SheatheItemToInventory@@UAEPAXI@Z
//   (egod_carved_names.tsv, one PDB set, used as proven; FableWin.pdb gives the slot alias ??_E, Ego_r has no line), slot 0 of the RTTI-identified
//   vftable 0x0125C83C. ICF check (PRIORITY def11 "verify the ICF owner"): 0x006A08F0 is referenced by that one vftable dword and by no call / jmp
//   in .text, so it is no fold: one owner. Was ??_GSPairCPhysicsMeshInfoCountedPointer_006a08f0@@QAEPAXI@Z over a local pair model (a label
//   propagated from a body of the same shape); T3 route4-identity (0x006A08F0) names the same class: this run is that identity fix.
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A08F0, 96 bytes, thiscall, `ret 4`.
// Model: Option S thin row (agent DEF10, 2026-12-06, run sheatheG, DEF9 landing ruling 5: one unit with the owners): the landed owner
//   0x0069FFD0 (??0CCreatureAction_SheatheItemToInventory, shared engine/CCreatureAction_SheatheItemToInventory.h, R1 IMPLICIT_DTOR) stores the
//   vptr, so its TU emits the vftable and this slot-0 ??_G as a pick-any COMDAT. The owner TUs 0x0069FFD0 / 0x0069EF80 now also instantiate the
//   implicit destructor (their DestroyOne emitter, this run), so every landed copy of this ??_G expands the counted-pointer release inline as
//   retail does (96 bytes; 43 bytes calling ~CCountedPointer without it). A delete-new harness (0x0062E0B0 form) gains NEQ copy-ctor COMDATs
//   at 0x0062EBC0 / 0x006A0C50 (pk), so not used.
#include "../src/compiled/00/69/CCreatureActionSheatheItemToInventory_CCreatureActionSheatheItemToInventory_0069ffd0.cpp"
