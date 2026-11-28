# Landing nf480 round 2 (Account A, 2026-11-28): t1, r2a_1 (+ r2a_1b), k1_1 — agree_pdb 31,042 -> 31,044

Hand-back: `pending/2026-11-28_nf480_handback/round2/` (NOTES.md "Round 2", STATUS.tsv, RENAME2_STATUS.tsv, T3_LINES.tsv, CLASS_RANK.tsv).
Tools: `naming_batch/agent_tools/nf480/` (finalize480, sandbox480, tablescan480 updated; classrank480 new).

## t1 (`2026-11-28_landing_nf480_t1`): table-only, 1 delete
`?UpdateEvents@CKeyboardDX@@QAEXXZ` at 0x00AB6240, witness 0x00AB69F0. The witness's HEAD object binds only the PDB `UpdateKeyEvents`, and the
compiled census of the 6 other landed sources naming UpdateEvents is NONE. The other 62 of the 71 "not located" lines still reference the old
spelling (port-blocked; libclang is not installed on this lane, so the locator missed them, R481-4).

## r2a_1: rename2's WIDTH twins and the q2 stub renames (7 rows, `--release-t3 rename2`)
- 0x0048DBC3, 0x00499880, 0x00644424, 0x009BE980, 0x009BECE0 now bind `VIRTUAL_SCREEN_WIDTH` (rename2 had landed their HEIGHT halves).
- 0x009E1D00, 0x009E1D50 carry a test stub renamed with the row. The first land_scripted run copied rows only, so both failed the landing
  recheck with LINK_FAIL and were restored. land_scripted.py now lands a run's `tests/<addr>_test.cpp` with its row (and restores it with the
  row); the two rows landed as `2026-11-28_landing_nf480_r2a_1b`, 2 of 2 PASS.
- NF480 gates: RELOCATION_MATCH PASS, objgate ALL_EQ, name_gate NO_WORSE, pk OK, xrcheck OK; no landed row defines either global (link
  duplicates 0 -> 0).
- Table: 5 deletes (3 + 2), 2 rewitness lines (HAND_TABLE_CHANGES, applied with apply_table.py, 0 misses) onto 0x00499D90 and 0x009EAD60.

## k1_1 (`2026-11-28_landing_nf480_k1_1`): R480-5, 0x00449CB0
Local `struct CPlayer` -> `class CPlayer { public:`; the full rename map is exactly GetPlayer `AAV` and SwitchPlayerCharactersWith `AAV1`,
both their targets' PDB names. Table 1 add + 1 delete; the GetPlayer `PAU` line keeps a stale witness (R480-7 debt). 1 of 1 PASS.

## After
Tracker: agree_pdb 31,044 (NF480's sandbox dry run), T1 1,742. 0x004888C0 and 0x00AB6240 -> agree_pdb.
T3: the round-1 `nf480` family line is split; the five R480-2 per-shape `??_7` lines are appended; one `nf481` family line booked.
Held: 0x00962A90 until the nf293 RegisterCombatant unit lands. Not done: the class-port route (step 4) and the R480-3 pilot.
