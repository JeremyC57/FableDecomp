# P4B_R13A: the CDefPointer<T> out-of-line Release / ~ copies of 13 multi-T and 4 single-T TUs onto their FableWin names, plus two STLport bound respells (133 tracker moves)

PLAN5 agent B, round 13 (lane `$S/p4b/r13`). Units: `group:?Reset@AutoTinyCountedHandle@@QAEXXZ` and `group:?Release@CIVCP@@QAEXXZ` (D5,
one kit for both because their rows share TUs), C5 0x0042AE90 / 0x00A609C0. DECISIONS.tsv (132 lines) passed
`decisions_check.py --pending --rows` before any edit.

## Rows: 132 (130 self respells of the shared counted-pointer stand-ins, 2 STLport respells)
- **0x005B3167** (binder of 0x0042AE90): the row-local `_Rb_tree` model declares `_M_lower_bound` private, as STLport 4.6.2 `_tree.h` does
  (QBE -> ABE). Proven OBJEQ. 0x0042AE90 now has one spelling, the one the self and binder 0x0042C058 already use (T3 P4B_R7FIX 0x005B3167).
- **0x00A609C0** (self): its model of `pair` is now `struct pair` (STLport 4.6.2 `_pair.h`) and its `_M_lower_bound` is private, so the self
  spells what its only binder 0x00A617E0 relocates to since P4B_R7FIX2. Proven LEAFEQ (T3 P4B_R7FIX2 0x00A609C0).
- **8 single-T rows (one PDB):** nf426's HOLD "single T, one source only" rows. Each FableWin.pdb module lists ?Release@ and ??1 of exactly
  one CDefPointer<const T>, and retail holds exactly two copies, placed lower = Release, higher = ~CDefPointer, as in nf426's accepted rows.
  Covered by the one-PDB rule (owner 2026-11-30; coordinator ruling 2026-12-17: the rule covers nf426's second-source requirement):
  player CHeroCombatDef 0x0048AD60 / 0x0048C5A0, quest_manager CQuestCardDef 0x004B6B30 / 0x004B7D40, tc_tavern_game_card_sorting
  CTavernGameCardBaseDef 0x007D5C00 / 0x007D5CA0, Engine_Sky_Renderer CSkyDef 0x00B66B90 / 0x00B66BF0. No descriptive line.
- **122 multi-T rows (placement best guess, coordinator ruling 2026-12-17 item 3):** nf426's HOLD "count-equal multi-T TU (T set proven,
  per-copy order not)" rows in 12 TUs, with tc_register and tc_in_game_menu completed by their same-shape copies inside the TU span
  (0x004D9B9F, 0x00485015):
  - The name is a PDB name. FableWin.pdb's module stream lists the T set, and retail holds as many copies as the module lists names.
  - Precondition measured: the bytes cannot decide the placement. All copies of a TU have one catalog byte string (13 of 13 TUs) and no
    relocations (the Delete call goes through vtable slot 1).
  - The guess: retail VC7.1 /O1-/O2 emits a TU's out-of-line Release copies as one group before the ~CDefPointer group (NF426 toy TUs;
    retail tc_register's two runs of 28 copies about 0x3000 apart). Inside each group the T order is the module's listing order of that
    member (`plan_mt.py`).
  - Recorded per address in the new table **`rebuild/oracles/placement_guesses.tsv`** (staged, 122 lines; `address symbol basis note`,
    basis `group-then-module-order`), not in descriptive_names (PDB names). DECISIONS.tsv lines have an empty basis and `placement:...`
    in the evidence column.
  - TUs: tc_register 55 (+0x004D9B9F, see LEFT), world_map 12, combat_manager 8, tc_in_game_menu 7, tc_container_reward_hero 6, tc_fishing 6,
    dene_scripting_tools 4, combat_action_troll 4, tc_carrying 4, tc_creature_generator 4, tc_drain_life 4, tc_tavern_game_coin_base 4,
    thing_manager 4.
- **Row form for all 130:** nf426's generator (`gen426.py`; lane copies `gen13.py` / `gen13b.py`). Each row is the explicit instantiation of
  engine/CDefPointer.h's member, keeping the HEAD row's own `#pragma optimize` line. The tests are self-contained behaviour models
  (`DefHandleModel`): a local `CDefPointer` model in a test is refused by the header policy (SHARED_HEADER_AVAILABLE, measured on the first build).
- **Catalog:** ORACLE_EDITS.tsv (130 `name` lines, e.g. `CDefPointer<const CInventoryDef>::Release`) and CATALOG_EDITS.tsv (130 `Module`
  lines). Without them the tracker classes the rows `catalog_standin`: the build's own check measured 130 of them (copy in
  `logs/FINDINGS_build.tsv`). No source file is renamed (NAME-R1).

## Measured, not built, or left (T3_ADD.tsv: 3 lines)
- 0x00ACA830 / 0x00AD6740 (+0x00AD24F0 / 0x00AD5630): parents-first. ACA830's copy becomes IDENTICAL only with BOUNDS_OUTOFLINE plus
  INSERT_UNIQUE_HINT_BODY, and then the TU changes 6 COMDATs and gains 31 (the T3 line has the list). Coordinator ruling: to T3.
- 0x004044D0, 0x00A9CB30, 0x00A9CFB0: one-PDB CIVCountedPointer copies, which need a header route (the generator covers CDefPointer only).
- lib_mesh_data_bank (10 rows): a CIVCountedPointer / CCountedPointer TU, so the CDefPointer placement does not apply.
- **0x004D9B9F (not lane B: TRUTH F2d):** the 56th tc_register copy. Under this kit's placement it is
  `??1?$CDefPointer@$$CBVCExplosiveTrailDef@@@@QAE@XZ` (copy 54 of 56). It keeps its current self `?Dest_val_release@@YIXPAUCIVCountedPointer@@@Z`;
  the name is left unbound for the TRUTH lane.
- **0x01229B40** pair thunk (with 0x013BADD8 / 0x0121EF70): agent C's (coordinator ruling 2026-12-17). Measured for C: `_$S2` has one
  reloc_bindings line (`_$S2 013badd8 0121ef70`); decisions_check's PER_TU already covers `_$S\d+`, so no PER_TU change is needed. The
  thin row's leaf is `_$E3`, and step 4p reads only `_$E1 -> _$E2`, so no EINIT_THUNKS line (`_$E3 01229b40 0121ef70` is already bound).
- The 292 other nf426 HOLD rows (136 boundary, 156 count mismatch) stay on nf426's T3 lines (the T is unknown).
- find / _M_find template-ness (round-13 item 4): already a T3 class line (P4B_R7FIX, T3 line 3269); nothing to add.

## Proof
`respell_batch.py build` (repo copy at 6e44330157): 132 rows proven, 0 left. 66 LEAFEQ lines (self respells); the others OBJEQ under the
rename map. Table: 1 delete (the QBE spelling of 0x0042AE90, last binder gone) and 130 adds (each new self at its own address).
SELF_SYMBOLS 130 lines.

## Tracker moves: 133 (EXPECTED_MOVES = the tracker dry run, `logs/tracker_dry.txt`)
- 130 standin -> agree_pdb (the 130 counted-pointer copies);
- 2 split_unknown -> agree_std (0x0042AE90, 0x00A609C0);
- 1 standin -> agree_unverified: 0x00428CBF. Its self `?CIVCountedPointer_Dest_val@@YIXPAUCIVCountedPointer@@@Z` was shared with
  0x00485015, so this kit leaves it with one address. It is a D5 record; it needs a name or a basis next.

## Passed / failed / unopened
- D5 one-PDB single-T: 8 passed, 3 CIVCountedPointer unopened (T3).
- D5 multi-T placement: 122 passed, lib_mesh_data_bank 10 unopened (T3), 0x004D9B9F not lane B.
- C5 respells: 2 passed. Parents-first 0x00AD6740: measured, T3.

## Gate
- `KIT_P4B_R13A_GATES_PASS`, gated at **fb3fd5a425** (run 2, 1390 s; `logs/gate.log`). Run 1 (7185f1f74a) passed steps 0 to 9 and stopped
  at step 10's size guard on STRONGDEF.txt (416 KB); the coordinator's strongdef_check fix (fb3fd5a425) splits the listing; run 2 is the kit unchanged.
- Step 3c: one name, one address: no new multi-name or multi-address symbol. Step 9 multi-target: 44 before, 44 after, none new.
- Step 5: pk_all NEQ 0; no-home copies gained: 0 stopping, 5 listed (unbooked, unreached).
- Step 6b: 131 new selves; 701 identical pick-any copies; 1,285 pre-existing outside DIFFERENT copies of the new CDefPointer names in rows
  whose include closure holds no kit file (listed in OUTSIDE_COPIES.txt, not a stop; this is nf426's exposed pick-any debt); 0 clashes, 0 HEAD debt.
- Step 7c / 7d: every row OBJEQ_RENAME or LEAFEQ PASS. Step 7: in-place kit, no new row objects (no LNK2005 / LNK1169 to read).
- Step 8: moves 133, expected 133; 0 addresses gain a spelling outside EXPECTED_MOVES; T3 lines added 3.
- Repo files changed besides rows / tests: the new `rebuild/oracles/placement_guesses.tsv` (staged), and through kit tables
  reloc_bindings (130 adds, 1 delete), self_symbols (130), auto-re-candidates names (130), build_candidates.ps1 Module (130), T3_PORT_QUEUE (3).

## T3 lines
- Strike: `P4B_R7FIX 0x005B3167` (QBE v ABE, closed here); `P4B_R7FIX2 0x00A609C0` (closed here).
- Reword: `P4B_EP5 0x00A609C0 0x00B2E830` -> 0x00B2E830 only; nf426 `self_identity_research` (434 copies): 130 now closed by P4B_R13A
  (8 one-PDB, 122 placement), so 304 remain (136 boundary, 156 count mismatch, 1 one-source 0x004044D0 plus the 2 lib_3d_mesh_file, 10 lib_mesh_data_bank, 0x004D9B9F).
- Added: T3_ADD.tsv (3 lines).

## Landing
- **Queue subject:** `land: 130 CDefPointer<T> out-of-line Release / ~ copies onto their FableWin names (8 one-PDB single-T, 122 multi-T with a recorded placement guess), 2 STLport bound respells, 133 tracker moves (PLAN5 kit P4B_R13A)`
- **Body:** `D5: nf426's held CDefPointer copies (shared stand-ins ?Reset@AutoTinyCountedHandle / ?Release@CIVCP) become explicit instantiations of engine/CDefPointer.h under the FableWin names; 8 single-T TUs under the one-PDB rule, 122 rows of 13 count-equal multi-T TUs placed Release group then ~ group in module order and recorded in the new rebuild/oracles/placement_guesses.tsv; catalog names and modules updated; C5: 0x005B3167's 0x0042AE90 bound private (OBJEQ), 0x00A609C0 struct pair + private bound (LEAFEQ); 130 table adds, 1 delete; 133 tracker moves.`
