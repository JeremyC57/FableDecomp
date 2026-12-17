# P4B_R17A findings (agent B, PLAN5 round 17)

1. **R16A search miss (correction).** Round 16 reported "no void const& member of CIVCountedPointer / CCountedPointer / CDefPointer in any
   PDB set" (R16A FINDINGS item 3). That search covered plain members only. FableWin.pdb lists a void const& MEMBER TEMPLATE,
   `??$SetDynamicCast@<U>@?$CDefPointer@<T>@@QAEXABV?$CDefPointer@<U>@@@Z` (CDefPointer<const T>::SetDynamicCast<const CDefClassBase>,
   and once <const CThingBaseDef> in tc_village), in many game modules. Ego_r and the Ego_d carved set have no SetDynamicCast. So
   brief item 1's best-guess route (ruling 5) does not apply: coordinator approved the PDB route (2026-12-17).
2. **All 42 "Assign" rows** (16 `?Assign@CIVCP@@QAEXPBU1@@Z`, 26 `?Assign@AutoTinyCountedHandle@@QAEXPAU1@@Z`) are byte-identical: 47 bytes,
   no relocations, no retail E8/E9 caller (callers.py checked on a known callee). The body is engine/CDefPointer.h's existing
   `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD` SetDynamicCast in size mode: explicit instantiation under the row's `#pragma optimize("s", on)`
   is EQ; without the pragma it is the 55-byte speed form (NEQ). No header change. T and U are forward-declared (the T def header is not
   needed; with engine/CTrapDef.h cl ran past 150 s).
3. **Per-module counts** (FableWin module listing of SetDynamicCast names vs rows bracketed into the TU): tc_trap 1/1, dene_scripting_tools 2/2,
   tc_in_game_menu 2/2, tc_inventory_base 2/2 (its CDefPointer<CInventoryDef const>::operator= returns *this, a different body) -> built.
   tc_shot_definition 2 names / 4 rows and tc_village 2 / 4 -> LEFT. The other 27 rows bracket between two different modules (agree_pdb anchors
   of different TUs on each side; landed neighbours with one-module names interleave modules, e.g. tc_shot_definition / tc_shot_definition_base
   around 0x007BE70B, tc_hero_stats / tc_register / tc_hero_appearance around 0x0057F846) -> LEFT (coordinator: no T3 for TU uncertainty).
