// CAIScratchpadDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CAIScratchpadDef's vftable 0x0126D014
// Leaf: ??_GCAIScratchpadDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007ACAA0, 30 bytes: call 0x007ACAC0 (~CAIScratchpadDef), the flag test, operator delete, `ret 4`.
// Identity: retail RTTI places 0x007ACAA0 in slot 0 of CAIScratchpadDef's vftable 0x0126D014 (rebuild/manifest/rtti-vtables.tsv). The body is scalar,
//   so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCAIScratchpadDef@@UAEPAXI@Z` in Ego_r and FableWin.
// Unit: Ego_r and FableWin both list CAIScratchpadDef::`scalar deleting destructor' in tc_ai_scratchpad.obj, the object that also holds 0x007ABB30's
//   own function ??0CAIScratchpadDef@@AAE@XZ.
// Option S thin row (owner ruling 2026-11-24; EXTRA_RULES 2026-12-15, K02): the landed unit 0x007ABB30 stores CAIScratchpadDef's vftable and emits
//   this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here; it is included below with no code of its own.
// Naming kit N1_E1SP (PLAN3 E1): was ?CAIScratchpadDef_scalar_deleting_destructor@@YIPAXPAVCAIScratchpadDef@@HI@Z, a stand-in model.
#include "../src/compiled/00/7a/CAIScratchpadDef_CAIScratchpadDef_007abb30.cpp"
