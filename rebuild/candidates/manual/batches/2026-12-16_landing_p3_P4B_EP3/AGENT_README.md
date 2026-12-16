# P4B_EP3: 21 static initializer / atexit pairs from pool (2), plus the two 32-byte array pairs (the pool (2) pilot)

PLAN4 wave 2, agent B; rulings R1 / R1b / R2, the route P4B_EP0 and P4B_EP1 proved (landed 7b959943b4, dea23cd577). **Tracker moves: 63**
(3 per pair), equal to the gate's step 8. Pilot threshold 40 %: **21 of 22 attempted pairs close all three addresses (95 %)**; the one held pair
is a gate-tool question, not a route failure (below).

## The no-build table: pool (2) is mostly EP1-shaped

Pool (2) is the 34 split_fixable datums of `plan4/EINIT_DATUMS.tsv` with `einit_row_binds_pdb_spelling = n` (`logs/POOL2_TABLE.tsv`).
For each datum, the initializer is the row that binds the stand-in thunk's address as `_$E2` in reloc_bindings.tsv. Census pairs
(f2ece792a5) show which spellings each binder of the datum carries:

| class | datums | what it needs |
|---|---:|---|
| A: the initializer already binds the PDB name; the thunk row is the only stand-in binder | 20 | an EP1 pair, no type change (19 here, 1 held) |
| A2: as A, but another binder row spells a stand-in or another letter | 4 | a B7 binder respell first (0x007BF000 const letter; 0x00753BA0 for two datums; 0x005DCF70) |
| B: the initializer binds a stand-in (type or letter change in the initializer TU, ruling R2) | 5 | 0x013BABD0 (`2PAV..A` v `0QBV..B`), 0x013CA79C (CStatic stand-in type), 0x013CAA38 and 0x013D2E2C (the initializer binds no datum spelling), 0x0143E8EC (access letter `2` v `1` on CScriptThing::NullString) |
| no stand-in thunk row | 5 | initializer or binder respells only (0x01388A80, 0x013B8C14, 0x013BC870, 0x013C82F8, 0x0143B8E0) |

EINIT_DATUMS' flag was `n` for class A because its standin_einit_rows column was empty there. The census shows each such initializer
binds the PDB spelling itself. So no datum in this pilot needs R2's type change. Classes A2 and B and the no-thunk datums stay open for R2
kits. Each B datum's initializer TU gets the includer and copy check when its kit is built.

The two 32-byte CCharString array pairs left over from pool (1) are folded in: 0x012294A0 (CTCWife::CourtingAdviceGroupNames) and
0x01229DF0 (CTCOracleMinigame::SymbolStrings). Class A also holds a third array pair, 0x0122AEF0 (NPCAttitudeStrings). The remaining pool (1)
pair, 0x0122A9F0, is not in this kit: its initializer file has a landed includer, 0x009F4A30.

## Screen and probe (no kit build)

- Screen (`logs/EP3_SCREEN.tsv`; `p4b/ep0/ep0_screen.py`, each initializer compiled with its own catalog flags): all 24 class A and A2
  initializers emit a `_$E2` graded **EQ** against retail at the thunk address (bytes and relocation targets). The two array pairs are EQ
  from the EP0 screen.
- Precheck (`logs/EP3_PRECHECK.tsv`): for the 22, both rows have census cache entries. The thunk row is the last binder of its
  `g_AutoTiny*Object(s)_<datum>` stand-in. The `Invoke` destructor stand-ins keep other binders (28 / 203 / 7), so they do not move. No
  landed includer or "owner TU" copy of either file, and no pending kit names either row.
- One-pair probe: the thin rows of 0x012294A0 (array), 0x01228980 (single object) and 0x0122AEF0 regrade **RELOCATION_MATCH with test PASS**.
  Their initializers regrade unchanged.
- The builder (`logs/ep_build.py`, EP1's with two changes):
  - an array-shape behaviour model (the static array destroyed last to first) for `e2_len == 32`;
  - a HEAD leaf taken from self_symbols.tsv when the HEAD row has no `// Leaf:` line. The three array rows were `?CreateCRC@@YIXXZ`
    stand-ins, a name 8 addresses share.
- The strict regrade of the 22 initializer owners at HEAD shows no header warnings, so `HDR_AS_HEAD.txt` is empty.

## The pairs (all EQ on the screen; per pair exactly as in P4B_EP1)

Each thunk row's source is replaced in place by an Option S thin row: `// Leaf: _$E2`, an `#include` of the initializer's file, and no
code of its own. Its test becomes a behaviour model with the same PassPattern. The initializer is an unchanged owner. Per pair the kit carries:
- one `OPTION_S.tsv` line (thunk to initializer) and one `DATUM_WITNESSES.tsv` line (step 4w measured all 21);
- one `TABLE_CHANGES.tsv` delete: the stand-in datum spelling whose only binder was the thunk;
- one `ORACLE_EDITS.tsv` name: the PDB proc `dynamic atexit destructor for ...`, found in both Ego_r.pdb and FableWin.pdb in objects of the
  same basename for all 21.

The three array rows' old oracle name, `CFontBankStateBlock::CreateCRC`, was label propagation across byte-identical bodies.

| datum | static (PDB) | initializer | thunk (Option S thin row) | destructor |
|---|---|---|---|---|
| 0x013B866C | `?GForceStartingHolySite@@3VCWideString@@A` | 0x01219FE0 | 0x01228980 | `??1CWideString@@QAE@XZ` |
| 0x013B89D8 | `?GResetProgressTipText@@3VCWideString@@A` | 0x0121A3E0 | 0x01228C40 | `??1CWideString@@QAE@XZ` |
| 0x013B89DC | `?GResetProgressTipTitleText@@3VCWideString@@A` | 0x0121A400 | 0x01228C50 | `??1CWideString@@QAE@XZ` |
| 0x013BAB08 | `?LoadAllSectionName@CLevelLoader@@2VCCharString@@A` | 0x0121E140 | 0x012293E0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC30 | `?PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME@@3VCCharString@@B` | 0x0121E600 | 0x01229650 | `??1CCharString@@QAE@XZ` |
| 0x013BAC34 | `?SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME@@3VCCharString@@B` | 0x0121E620 | 0x01229660 | `??1CCharString@@QAE@XZ` |
| 0x013BAC38 | `?START_WEAPON_POINT_NAME@@3VCCharString@@B` | 0x0121E640 | 0x01229670 | `??1CCharString@@QAE@XZ` |
| 0x013BAC3C | `?END_WEAPON_POINT_NAME@@3VCCharString@@B` | 0x0121E660 | 0x01229680 | `??1CCharString@@QAE@XZ` |
| 0x013BAC40 | `?START_WEAPON_POINT_NAME_2@@3VCCharString@@B` | 0x0121E680 | 0x01229690 | `??1CCharString@@QAE@XZ` |
| 0x013BAC44 | `?END_WEAPON_POINT_NAME_2@@3VCCharString@@B` | 0x0121E6A0 | 0x012296A0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC48 | `?MAIN_FOCAL_POSITION_NAME@@3VCCharString@@B` | 0x0121E6C0 | 0x012296B0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC4C | `?CAMERA_FOCAL_POSITION_NAME@@3VCCharString@@B` | 0x0121E6E0 | 0x012296C0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC50 | `?TARGETING_CURSOR_POSITION_NAME@@3VCCharString@@B` | 0x0121E700 | 0x012296D0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC54 | `?EYE_LEFT_DUMMY_OBJECT_NAME@@3VCCharString@@B` | 0x0121E720 | 0x012296E0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC9C | `?ACTION_POINT@@3VCCharString@@B` | 0x0121E960 | 0x01229800 | `??1CCharString@@QAE@XZ` |
| 0x013BACA0 | `?ACTION_POINT_01@@3VCCharString@@B` | 0x0121E980 | 0x01229810 | `??1CCharString@@QAE@XZ` |
| 0x013BACC0 | `?CHIMNEY_FOCUS_START_NAME@@3VCCharString@@B` | 0x0121EA80 | 0x01229890 | `??1CCharString@@QAE@XZ` |
| 0x013BACDC | `?STAB_POS@@3VCCharString@@B` | 0x0121EB60 | 0x01229900 | `??1CCharString@@QAE@XZ` |
| 0x0143E934 | `?NPCAttitudeStrings@@3PAVCCharString@@A` | 0x01224CE0 | 0x0122AEF0 | `??1CCharString@@QAE@XZ` |
| 0x013BAB30 | `?CourtingAdviceGroupNames@CTCWife@@0QBVCCharString@@B` | 0x0121E210 | 0x012294A0 | `??1CCharString@@QAE@XZ` |
| 0x013BAE94 | `?SymbolStrings@CTCOracleMinigame@@0QBVCCharString@@B` | 0x0121F280 | 0x01229DF0 | `??1CCharString@@QAE@XZ` |

## Held: 0x0143E91C / 0x01224CA5 / 0x0122AE74 (gate run 1, `logs/gate_P4B_EP3_run1_leafeq_stop.log`)

The first gate, with 22 pairs at 0d33878b4d, stopped at step 7d: `LEAFEQ FAIL` for 0x0122AE74.
- What differs: the section characteristics, nothing else. The thin row's `_$E2` sits in `.text$yd` with alignment 1, while the HEAD
  stand-in's `.text` has alignment 16.
- What is equal: size (10), raw bytes, and both relocations under the map.
- Why alignment 1 is right: the initializer TU 0x01224CA5 is size-optimised (`#pragma optimize("s", on)`; its header comment says
  "packed, unaligned"), and retail's thunk sits at the unaligned 0x0122AE74. So the new alignment agrees with retail; HEAD's 16 did not.

The pair was taken out (its 3 moves with it) rather than changing LEAFEQ in a naming kit. **Question for the coordinator:** may step 7d
accept a difference in the alignment bits only, when bytes and relocations are equal? If yes, this pair lands in the next pair kit for 3 moves.

## Gate (`logs/gate_P4B_EP3.log`): KIT_P4B_EP3_GATES_PASS

Gated at **75b14452da**, which contains P4B_EP1's landing dea23cd577. Agent B's worktree, the kit's stub land_check.sh, 232 s.

| step | result |
|---|---|
| 1 / 1e | include_gate: 42 changed paths, 0 includer lines, 21 `src/compiled` includes checked in exact case; header policy 0 gained warnings |
| 3 / 3c / 3d | 21 deletes, misses 0; multi-target 44 -> 44, none new; self_symbols at 2+ addresses 1,026 -> 1,026; 21 symbols leave the tables, 0 still a live self |
| 3b | residual binders 0 |
| 4 | 42 / 42 MATCH or RELOCATION_MATCH with PASS (strict headers and leaf) |
| 4w | datum witnesses: 21 added, 0 refreshed, 0 already present (`logs/DATUM_WITNESS.txt`) |
| 5 | pk_all EQ 29, NOADDR 21 (the TU-local `_$E1` in each thin row object), NEQ 0; no-home copies gained 0 |
| 6 / 6b | no vftable; 0 new selves; no OUTSIDE lines; STRONGDEF empty |
| 7 / 7d / 7b | in-place kit; LEAFEQ PASS x21 (10 or 32 bytes, 2 relocations each); owner link 42 objects one per unit: 0 LNK2005, gained 0 |
| 8 | **moves 63, expected 63**; 0 addresses gain a spelling; T3 lines added 0 |

### LNK2005 (static-pair rule, ruling R1), kept apart from LNK1169

- Unit link (step 7b, one object per unit): 0 LNK2005, 0 LNK1169.
- Per-row link of each pair, from the gate's own thunk and initializer objects (`logs/pair_link_summary.tsv`, `logs/pair_link_lnk2005.log`):
  **exactly one LNK2005 per pair, on that pair's static** (21 of 21 match the table above), plus the one LNK1169 summary each such link ends with.
- Definer census (`orphan_check.py --symbols` on the kit tree, `logs/datum_definers.tsv`): each static is defined by its initializer and
  by its thin thunk row (the same TU) and by no other landed object.
- The coordinator books one static-pair DEBT line for this kit in NAME_FIXES_QUEUE at landing (as for EP1).

### Tracker moves (EXPECTED_MOVES = step 8)

EXPECTED_MOVES comes from the tracker dry run of the 22-pair measurement copy (`logs/tracker_dry_measurement_22.txt`: 66 moves, 3 per pair),
less the held pair's 3 lines. The gate's step 8 confirmed 63.

| kind | moves |
|---|---:|
| datum split_fixable -> agree_pdb | 21 |
| initializer row standin -> agree_std | 21 |
| thunk row split_unknown -> agree_std | 21 |
| **total** | **63** |

Passed / failed / unopened by kind:
- pairs: 21 passed, 1 held (the LEAFEQ question), 0 failed.
- pool (2) unopened: A2 4, B 5, no-thunk 5.
- pool (1) unopened: 0x0122A9F0 (includer).

Multi-target unchanged; step 3c unchanged. N1_TOOLS3 lines: NEQ 0, no bookings, no listed copies.

## T3

Every datum, initializer and thunk address was grepped in T3_PORT_QUEUE.tsv: none is named. No line fixed or added.

## Files

- `logs/ep_build.py`: the kit writer.
- `logs/POOL2_TABLE.tsv`, `logs/EP3_SCREEN.tsv`, `logs/EP3_PRECHECK.tsv`: the no-build table, the screen and the precheck.
- `logs/tracker_dry_measurement_22.txt`: the dry run. It ran on a measurement copy that staged the witness lines as an oracle replace for the
  names14 dry check; that copy was never gated or landed.
- `logs/pairs.tsv`, the two gate logs, DATUM_WITNESS.txt, STRONGDEF.txt, OUTSIDE_COPIES.txt, and the pair link and definer census files.

## Landing block

- Queue subject: `land: P4B_EP3, 21 more static initializer / atexit pairs (pool 2 plus the two array thunks) as Option S units, 63 tracker moves`
- Body: `PLAN4 ruling R1 / R1b / R2, after P4B_EP1. 21 stand-in atexit thunk rows (18 single CCharString / CWideString statics, 3 CCharString arrays) become Option S thin rows of their initializers, so VC7.1 emits _$E2 for the PDB-named statics; oracle names take the PDB atexit procs (Ego_r + FableWin); 21 stand-in datum spellings leave reloc_bindings; 21 measured datum witness lines (step 4w). Per pair: datum split_fixable -> agree_pdb, initializer standin -> agree_std, thunk split_unknown -> agree_std. Static-pair LNK2005: one per pair in a per-row link, 0 in the unit link. Held: 0x0122AE74 (LEAFEQ alignment-only question).`
