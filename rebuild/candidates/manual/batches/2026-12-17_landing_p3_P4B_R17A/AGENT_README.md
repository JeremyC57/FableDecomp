# Kit P4B_R17A (respell_batch.py): size-mode CDefPointer<const T>::SetDynamicCast<const CDefClassBase> copies onto their FableWin names

Agent B, PLAN5 round 17 (brief work order item 1, the "Assign groups"; coordinator approval of 2026-12-17 to take the PDB route). Unit:
D5_shared_counted_pointer (assign/b), groups `?Assign@CIVCP@@QAEXPBU1@@Z` / `?Assign@AutoTinyCountedHandle@@QAEXPAU1@@Z`.

## Why not the best-guess route
FableWin.pdb names a void const& member: the member template `CDefPointer<const T>::SetDynamicCast<const CDefClassBase>`,
`??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBV<T>@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z`. The round-16 search covered
plain members only (FINDINGS.md item 1). The name is in FableWin only, so it is one-PDB (owner rule 2026-11-30): used as proven, no descriptive line.

## Rows: 7 self respells (no header change)
All 42 group rows are byte-identical (47 B, no relocations, no retail caller). The body is engine/CDefPointer.h's existing
`FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD` SetDynamicCast compiled in size mode (GOTCHAS 2026-11-24: REREAD alone in a size TU). Each row
keeps its HEAD `#pragma optimize("s", on)`, defines `FABLE_RETAIL_DEF_CLASS_BASE` + `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD`, includes
engine/CDefPointer.h, forward-declares CDefClassBase and T, and explicitly instantiates the member. Tests are self-contained behaviour models.
- proven (count-equal: the module lists one name and the TU holds one copy): 0x00788DBE CTrapDef (tc_trap).
- placement guesses (module-order, `rebuild/oracles/placement_guesses.tsv`, 6 lines; copies adjacent, no anchor between):
  dene_scripting_tools 0x00CD2671 CScriptDef / 0x00CD26A8 CCutsceneDef; tc_in_game_menu 0x00485657 CCreatureDef / 0x00485686 CInventoryDef;
  tc_inventory_base 0x005C09F6 CInventoryCategoryDef / 0x005C0A25 CResurrectionItemDef (that module's CDefPointer<CInventoryDef const>::operator=
  returns *this, a different body, so it is not a candidate).
- Catalog: ORACLE_EDITS.tsv (7 `name` lines `CDefPointer<const T>::SetDynamicCast<const CDefClassBase>`), CATALOG_EDITS.tsv (7 `Module` lines
  `CDefPointer<const T>`), as in P4B_R16A. DECISIONS.tsv: 7 lines, `decisions_check --pending --rows`: all pass. placement_guesses staged =
  the landed file plus these 6 lines. RESERVED / SHARED_ROWS / pending kits / plan5 decisions: none of the 7 rows listed.

## LEFT (35 rows of the two groups, no T3 line: coordinator, TU uncertainty is not T3)
- tc_shot_definition 0x007BE70B, 0x007BE73A, 0x007BE769, 0x007BE798 (2 names, 4 copies); tc_village 0x0065E5B7, 0x0065E689, 0x0065E7F6,
  0x0065E825 (2 names: SetDynamicCast<const CDefClassBase> for CVillageDef, <const CThingBaseDef> for CThingBuildingDef; 4 copies).
- TU not settled (anchors of different modules on each side, neighbours interleave modules): 0x0042A6C3 0x0042A6F2 0x0042A721 0x0042A750
  0x0042A7A1 0x0042A7D0 0x0042FE4E 0x0042FE7D 0x0045098C 0x0057F846 0x0057F875 0x0057F8D1 0x00592E40 0x00592E6F 0x00592E9E 0x00592EE3
  0x00592F12 0x00592F41 0x005B19D9 0x005B1A08 0x005BA957 0x005CC010 0x005F8121 0x005F834A 0x005F8379 0x005F83A8 0x006557A0.

## Tracker moves: EXPECTED_MOVES.tsv (= the tracker dry run, `logs/tracker_dry.txt`)
7: 1 standin -> agree_pdb (0x00788DBE), 6 standin -> agree_descriptive (placement_guesses). The build's FINDINGS.tsv predicted agree_pdb for
all 7 before the catalog / placement edits were added; the dry run is authoritative.

## Passed / failed / unopened
D5 SetDynamicCast (Assign groups): 7 passed, 0 failed, 35 LEFT (unopened: TU or T not settled).

## Gate
Gated at abd0e62ae6 (`$S/gate_slot.sh bash gate17.sh P4B_R17A OUT`): `KIT_P4B_R17A_GATES_PASS` (119 s; log `logs/gate.log`). Step 4: 7 rows
LEAFEQ PASS (47 bytes, 0 relocations). Step 4b: no header staged. Step 5: pk_all EQ 5, NOADDR 16, NEQ 0; 16 no-home pick-any copies listed
(unbooked, unreached: the select-any Release / AddRef / InternalGetObject helpers the explicit instantiation emits; `logs/NOHOME_gained.txt`).
Step 6b: 7 new selves, 2 identical pick-any copies, 0 T3 pick-any debt, 27 pre-existing outside copies listed (landed GetDef / GetSubDef owners
that carry their own SetDynamicCast<T> COMDAT; `logs/OUTSIDE_COPIES.txt`). Step 7b: the new owner objects link clean (0 LNK2005 / LNK1169);
HEAD's 7 stand-in objects gave 7 LNK2005 lines (the shared stand-in name), which this kit removes. Step 8: moves 7 = EXPECTED_MOVES 7.
Multi-target / step 3c: 7 distinct new selves, one per address. No T3 lines fixed or added.

## Landing
- **Queue subject:** `land: 7 size-mode CDefPointer<const T>::SetDynamicCast<const CDefClassBase> copies take their FableWin names (1 one-PDB, 6 with a recorded placement guess), 7 tracker moves (PLAN5 kit P4B_R17A)`
- **Body:** `D5 Assign groups: the 47-byte relocation-free stand-in copies ?Assign@AutoTinyCountedHandle / ?Assign@CIVCP are FableWin.pdb's void const& member template CDefPointer<const T>::SetDynamicCast<const CDefClassBase> (the round-16 search missed member templates). The rows of tc_trap, dene_scripting_tools, tc_in_game_menu and tc_inventory_base become explicit instantiations of engine/CDefPointer.h (SETDYNAMICCAST_REREAD, size mode); no header change. 35 rows of the groups stay LEFT (TU or T not settled).`
