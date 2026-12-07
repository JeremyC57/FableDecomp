# runs/mc: vector<NInventory::CCategory>::_M_clear 0x005C2C42 (DEF44 NAME_FIXES)

One row, strict headers + strict leaf, RELOCATION_MATCH PASS, first compile. It is the 0x005C1F1F recipe with NInventory::CCategory. The
spelling is STLport's protected `_M_clear` (template structure; no PDB carries it, a plain std spelling, so no DESCRIPTIVE line).
- **TABLE_CHANGES:** delete `?AutoTinyFinishRead_005c2a8e@@YIXPAX0PAD@Z` (005c2a8e, witness 005c2c42; rewitnessed there by landing def44 da).
  The port calls 0x005C2A8E's self `__destroy_aux<CCategory*>`. Census: no other referencer.
- `?_M_clear@CCategoryVector@@QAEXXZ` (witness 0x005C2C65, `_M_insert_overflow`, outside the run) still binds 0x005C2C42, so that row stays
  split_unknown (NAME_FIXES).
- **New self-contained test:** the HEAD test modelled the made-up AutoTiny free function. The pass pattern is unchanged.
- EXPECTED_MOVES: 0x005C2A8E split_unknown -> agree_std.
