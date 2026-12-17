# Kit P4B_R18A (respell_batch.py): 9 size-mode CDefPointer<const T>::SetDynamicCast<const CDefClassBase> copies placed by two-module bracket count

Agent B, PLAN5 round 18 (brief work order item 1, the 35 LEFT SetDynamicCast rows of P4B_R17A). Unit: D5_shared_counted_pointer (assign/b),
groups `?Assign@CIVCP@@QAEXPBU1@@Z` / `?Assign@AutoTinyCountedHandle@@QAEXPAU1@@Z`. Same recipe and generator as the landed P4B_R17A
(411b8e55f1), with the coordinator's round-18 ruling on combined bracket counts.

## Rule applied (coordinator ruling, round 18 item 1)
Where rows sit between agree_pdb anchors of two different FableWin modules and the bracketing modules' listed
`CDefPointer<const T>::SetDynamicCast<const CDefClassBase>` names (less any already placed) together equal the row count exactly, the rows take
their T in combined listing order (lower module first, each module in FableWin listing order). Each row gets a placement_guesses line naming
both modules and the count. Brackets: the R16 anchor method (`r16/tu16ro.py`: nearest agree_pdb rows whose PDB spelling is in one module).
Every T name used occurs once in all of FableWin's module listings.

## Rows: 9 self respells (no header change), all placement guesses (module-order)
- tc_hero_stats (2) + tc_register (1) = 3 rows: 0x0057F846 CSpecialAbilitiesDrunkennessDef, 0x0057F875 CHeroDef, 0x0057F8D1
  CInterestingToVillagersDef.
- tc_inventory (1) + creature_action (5) = 6 rows: 0x00592E40 CLightDef, 0x00592E6F CGiftDef, 0x00592E9E CAppearanceModifierDef,
  0x00592EE3 CBonusItemDef, 0x00592F12 CContextSensitiveItemDef, 0x00592F41 COpinionOfHeroDef.
- Each row keeps its HEAD `#pragma optimize("s", on)`, defines FABLE_RETAIL_DEF_CLASS_BASE + FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD,
  includes engine/CDefPointer.h, forward-declares CDefClassBase and T, and explicitly instantiates the member (47 B, no relocations).
- Catalog: ORACLE_EDITS.tsv (9 `name` lines), CATALOG_EDITS.tsv (9 `Module` lines `CDefPointer<const T>`), as P4B_R17A. DECISIONS.tsv: 9 lines,
  `decisions_check --pending --rows`: all pass. placement_guesses staged = the tip file (with R17A's 6 lines) plus these 9 lines.
  RESERVED / SHARED_ROWS / pending kits / plan5 decisions: none of the 9 rows listed.

## LEFT (26 rows of the two groups, no T3 line)
- Brackets whose counts are not exact (rows / unplaced names): tc_in_game_menu|ui_manager 6/9 (0x0042A6C3 0x0042A6F2 0x0042A721 0x0042A750
  0x0042A7A1 0x0042A7D0; tc_in_game_menu's 2 names were placed by R17A); new_frontend_game_component|definition_manager 2/5 (0x0042FE4E
  0x0042FE7D); definition_manager|progress_debug_display 1/4 (0x0045098C); tc_inventory_trade|tc_inventory_item 2/7 (0x005B19D9 0x005B1A08);
  tc_inventory_clothing|thing_player_creature 1/6 (0x005BA957); definition_manager|thing_object 1/5 (0x005CC010); tc_inventory_abilities|
  thing_player_creature 1/10 (0x005F8121); thing_player_creature|tc_inventory_abilities 3/10 (0x005F834A 0x005F8379 0x005F83A8);
  player_gui_draw_modules|thing_creature_base 1/5 (0x006557A0: two landed single-module neighbours name player_gui_draw_modules on both
  sides, 1 name CDoorDef, but those neighbours are not agree_pdb anchors).
- tc_shot_definition 0x007BE70B 0x007BE73A 0x007BE769 0x007BE798 (2 names / 4 copies); tc_village 0x0065E5B7 0x0065E689 0x0065E7F6 0x0065E825
  (2 names / 4 copies, one `<const CThingBaseDef>`).

## Tracker moves: EXPECTED_MOVES.tsv (= the tracker dry run, `logs/tracker_dry.txt`)
9: standin -> agree_descriptive (placement_guesses). The build's FINDINGS.tsv predicted agree_pdb / catalog_standin before the catalog and
placement edits were added; the dry run is authoritative.

## Passed / failed / unopened
D5 SetDynamicCast (Assign groups): 9 passed, 0 failed, 26 LEFT.

## Gate
Gated at 692bc40a4a (`$S/gate_slot.sh bash gate18.sh P4B_R18A OUT`): `KIT_P4B_R18A_GATES_PASS` (165 s; log `logs/gate.log`). Step 4: 9 rows
LEAFEQ PASS (47 bytes, 0 relocations). Step 4b: no header staged. Step 5: pk_all EQ 1, NOADDR 26, NEQ 0; 26 no-home pick-any copies listed
(unbooked, unreached: the select-any Release / AddRef / InternalGetObject helpers the explicit instantiation emits; `logs/NOHOME_gained.txt`).
Step 6b: 9 new selves, 8 identical pick-any copies in landed objects, 0 T3 pick-any debt, 31 pre-existing outside copies listed
(`logs/OUTSIDE_COPIES.txt`). Step 8: moves 9 = EXPECTED_MOVES 9. Step 3c: 9 distinct new selves, one per address. No T3 lines fixed or added.

## Landing
- **Queue subject:** `land: 9 size-mode CDefPointer<const T>::SetDynamicCast<const CDefClassBase> copies take their FableWin names by two-module bracket count, with recorded placement guesses, 9 tracker moves (PLAN5 kit P4B_R18A)`
- **Body:** `D5 Assign groups, round 18: the rows between agree_pdb anchors of tc_hero_stats / tc_register (2 + 1 = 3 names, 3 copies) and tc_inventory / creature_action (1 + 5 = 6 names, 6 copies) take their T in combined FableWin listing order (coordinator ruling), each with a placement_guesses line. Explicit instantiations of engine/CDefPointer.h (SETDYNAMICCAST_REREAD, size mode) as P4B_R17A; no header change. 26 rows of the groups stay LEFT (counts not exact).`
