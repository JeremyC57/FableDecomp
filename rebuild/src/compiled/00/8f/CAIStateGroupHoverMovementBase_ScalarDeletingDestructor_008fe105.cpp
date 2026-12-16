// CAIStateGroup_HoverMovementBase::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CAIStateGroup_HoverMovementBase's vftable 0x0128A1DC
// Leaf: ??_GCAIStateGroup_HoverMovementBase@@MAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FE105, 34 bytes.
// Identity: retail RTTI places 0x008FE105 in slot 0 of CAIStateGroup_HoverMovementBase's vftable 0x0128A1DC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCAIStateGroup_HoverMovementBase@@MAEPAXI@Z` in FableWin; `??_ECAIStateGroup_HoverMovementBase@@MAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CAIStateGroup_HoverMovementBase::`scalar deleting destructor' in one object, ai_brain_tables.obj, the object that also holds 0x0090292E's own
//   function ??_GCAIStateGroup_HoverWanderAroundThing@@UAEPAXI@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0090292E stores CAIStateGroup_HoverMovementBase's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CAIStateGroup_HoverMovementBase_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_HoverMovementBase@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CAIStateGroup_HoverMovementBase_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_HoverMovementBase@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/90/CAIStateGroupHoverWanderAroundThing_scalardeletingdestructor_0090292e.cpp"
