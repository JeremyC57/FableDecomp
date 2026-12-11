# Landing c32x_b1 (2026-12-11): six caller / self respells to PDB spellings that clear Codex pass 32 rows (units U1-U5, U7)

Agent C32X, coordinator account A, landing group C32XD (session_kit run_template: land_check pre / land / post). Lands in the same commit as
`batches/2026-12-11_landing_c32x_b1n` (five new Codex rows these units clear). Agent README: AGENT_README.md; diffs evidence/RESPELL_<addr>.diff
(spelling only; no bytes change).

| unit | landed row | change | name basis | Codex row cleared |
|---|---|---|---|---|
| U1 | caller 0x0091E480 | `_Methods` stand-in -> `?IsEnemyRunningAway@CAIStateGroup_HoverAttack@@IBE_NXZ` | Ego_r + FableWin | 0x0091E270 (b1n) |
| U2 | caller 0x00411250 | TransferIn pointer form -> the PDB reference form | Ego_r + FableWin | 0x004112A0 (b1n) |
| U3 | caller 0x007AA9E0 | -> `?IsValidTeleportPos@CTCAssassinRush@@AAE...` | Ego_r + FableWin | 0x007AA880 (not packaged: its test needs a port) |
| U4 | caller 0x007C0E80 | `g_bShotsEnabled` -> `?GEnableShots@NGlobalConsole@@3_NA` (engine/NGlobalConsole.h existing opt-in) | Ego_d (one PDB set) | 0x007C0AD0 (b1n) |
| U5 | caller 0x006AFBF0 | `g_bPhysicsStateFlagsEnabled` -> `?GDisplayPhysicsDebug@@3_NA` (engine/CThingPhysicalDebugInfo.h existing opt-in) | Ego_d (one PDB set) | 0x006A64D0 (b1n) |
| U7 | self 0x00822DF0 | `OperatorDelete_thunk_00822df0` -> `?DeleteData@?$CCountedPointer@VCOldFileFormatHeightMapCell3@@@@SIXPAX@Z` (Cell3 from engine/CFileFormatBrush.h) | FableWin (one PDB set) | 0x00825E00 (b1n) |

Grades (plain / strict, HEAD -> new): every row keeps RELOCATION_MATCH plain and its test PASS. Strict: 0x00822DF0 LEAF_MISMATCH -> RELOCATION_MATCH;
0x0091E480 RELOCATION_MATCH -> RELOCATION_MATCH; 0x00411250, 0x007AA9E0, 0x007C0E80, 0x006AFBF0 HEADER_POLICY -> HEADER_POLICY (HEAD's local
models; accepted because unchanged, ALLOW_HEAD_POLICY). No header changed.

## Table, names
- Five `replace` lines (TABLE_CHANGES.tsv), one per caller binding; multi-target 20 -> 20.
- DESCRIPTIVE_CHANGES.tsv (applied by the coordinator between pre and land): the descriptive_names lines for 0x0137573F (`g_bShotsEnabled`) and
  0x013B83C5 (`g_bPhysicsStateFlagsEnabled`) are deleted; both addresses now carry an Ego_d public (proven, one PDB set).
- SELF_SYMBOLS / relabel for 0x00822DF0 (manifest, catalog Module, auto-re-candidates name; CATALOG_CHANGES.tsv `auto_re_name`).
- Not done (not a gate): the Ghidra label `g_bShotsEnabled` at 0x0137573F (labels_landing_2026-11-11bl.tsv line 17) still reads the old name.

## Coordinator's checks (land_check reports)
- holds: claim C32XD done; no T3 line, live lock or open claim names any of the 6 rows
- results: RESULTS.tsv has one header and one line per row (6)
- stale: orig/ equals HEAD (12 files); head/payload.json equals a fresh payload for all 6 rows
- stale: HEAD graded into headwd/ and pk_all run on all 6 HEAD objects (pk_head_<addr>.tsv)
- lander: 6 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 6 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 2 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 6 rows): rows with a missing pair 0 of 6; control 8 of 8 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 6 expected moves; agree_pdb 34463, agree_std 5659
- Tracker: 6 moves, 0 new splits: 0x004112A0, 0x007AA880 agree_unverified -> agree_pdb; 0x00822DF0, 0x0091E270 standin -> agree_pdb; 0x0137573F,
  0x013B83C5 -> agree_pdb. The run's base snapshot was taken after the descriptive lines were deleted, so those two read agree_unverified (not
  the agent's agree_descriptive) as their old status; the end state is the agent's. Re-run with that expectation: PASS (logs/tracker_rerun.md;
  the agent's expectation: EXPECTED_MOVES.agent.tsv).
- T3_PORT_QUEUE lines naming these rows (nf308 0x007C0E80, nf322 / NF325 0x0091E480) were set aside for the land and restored; this unit
  settles none of them.
