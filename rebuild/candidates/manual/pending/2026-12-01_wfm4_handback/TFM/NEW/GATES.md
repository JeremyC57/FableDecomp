# NEW 0x0098E7D0 CThreadedFileManager::CloseAllStreamsForFile: gates

Land it after `../UNITS/TFM`. The row uses the unit's header opt-in `FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS`
(`../UNITS/TFM/HEADERS_TFM.diff`), so every gate below was taken with the unit applied: overlay = `UNITS/TFM/HEADERS/`, the unit's
TABLE_CHANGES (applied to a copy of the current table) / SELF_SYMBOLS / relabel.tsv for name_gate and the tracker.

**Verdict: ready** (round 2, R-WM4TFM-1 granted: R-WFM4-4 read per line).

**When taken (round 2):** at HEAD after the 05:51 wfm4 STAM landing: reloc_bindings `49b425867dbb`, catalog `60ec55841149`,
build_candidates `55e17f29c1b3`, self_symbols `63120e2c328b`, the whole `rebuild/include` tree `dbf53bea61b2`.
- These were pinned when the final run started (05:53:56) and again at its end: unchanged.
- The STAM landing changed `stlport/fable_containers.h`, which fable_map.h includes, so every compile gate was re-run after it.
- No grade was taken while `LANDING_IN_PROGRESS` existed.

## Round 3 (2026-12-02, after the landing): verify_2 items
NEW and UNITS/TFM landed at 06:17-06:20 UTC. The round-3 changes go in `../UNITS/TFM_R3/`, graded at the post-landing HEAD (`../UNITS/TFM_R3/evidence/gates_r3.txt`).
- **Table (verify_2 problem 1).** 0x009901D0 was split in the objects but not in the table. 0x00991350 binds the public QBE `_M_lower_bound`
  (untabled), and the one ABE line named 0x00991350 as witness. `../UNITS/TFM_R3/HAND_TABLE_CHANGES.tsv` adds the QBE line and rewitnesses the ABE
  line to 0x00990CD0. With it:
  - name_gate reads **FAIL (4)**: 0x0042A34E, 0x00464ACE, 0x009902D0 and now 0x009901D0, all split_unknown. Every other line is OK.
  - The tracker has 1 move, 0x009901D0 agree_std -> split_unknown 2 (`../UNITS/TFM_R3/EXPECTED_MOVES.tsv`).
  - "0 new splits" and "FAIL (3)" below held only while that binding was untabled.
- **0x009901D0 against R-WFM4-4 / R-WM4TFM-1.**
  - (b) holds: the row binds ABE, equal to the landed self character for character.
  - (a) holds in the objects: 2 spellings before UNITS/TFM (0x00991350 and 0x009906B0 bound QBE), and 2 after it and with NEW (0x00991350 QBE).
  - (a) does not hold in the uncorrected base tracker, which read agree_std because the table lacked the line. R-WM4TFM-2 (06:33): yes, (a) is counted on the corrected base.
  - DEBT.tsv has its own line (binder 0x00991350, port F-WM4TFM-6).
- **Inline-budget marker (verify_2 note).** Lines 3-4 of the row now name the device, the header opt-in
  FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30, in the `<device> -- <sites; evidence>` form (`../UNITS/TFM_R3/rows/0098e7d0.cpp`).
  - vland non-strict and strict: RELOCATION_MATCH PASS, test PASS.
  - The object is code-equal to the landed one: 169 of 170 sections equal, and only `.debug$S` differs, by the work-dir path.
  - Purity is genuine.

## Round 2 gates (as handed back, before the landing)

## vland (`work/r2/new_*.log`)
- Non-strict: RELOCATION_MATCH PASS, test PASS.
- Strict (stock catalog): RELOCATION_MATCH PASS, test PASS. The only WARN is STANDIN_LEAF against the old catalog name
  `_global::CThreadedFileManager_ProcessPendingRequests`, which CATALOG.tsv relabels.
- Strict with the CATALOG.tsv label and the unit's relabel shadow: RELOCATION_MATCH PASS, no WARN.
- 840 bytes, default flags (FLAGS.tsv empty).

## Test (R-WFM4-1): PASS
- The row body is verbatim (47 lines), with the row's own 16 defines and 3 engine includes.
- It runs the real CThreadedFileManager on engine/CThreadedFileManager.h, with real Win32 critical sections, events and alertable waits.
  Only the tree setup and the exercised erase operations are adapters.
- Control PASS. Two mutations FAIL: drop `--BlockPendingObjectProcessingRefCount`, and drop `delete itr->second`
  (`../UNITS/TFM/evidence/mutations.txt`).

## name_gate
- At HEAD (no unit): FAIL (6) (`evidence/name_gate_at_head.txt`).
- On top of the unit: FAIL (3) (`evidence/name_gate_on_top_of_units.txt`). Every FAIL line is a pre-existing split that the row
  neither opens nor widens. Every other line reads OK (no DESC, no DEBT, no header or code-rule FAIL).

  | address | spellings at HEAD | after UNITS | with NEW | (a) | (b) | DEBT line |
  |---|---|---|---|---|---|---|
  | 0x0042A34E | 10 | 10 | 10 | yes | yes | D: binders 0x0042ADB6, 0x004C36C0, 0x00519560, 0x0052D940, 0x0056A980, 0x00694020, 0x00783240, 0x009D6490, 0x009F03B0 |
  | 0x00464ACE | 4 | 4 | 4 | yes | yes | D: binders 0x009D0630, 0x00A27030, 0x00B91140 |
  | 0x009902D0 | 3 | 2 | 2 | yes | yes | D: opened by 0x0098EB20 / 0x0098EFF0 (the unit moves both); held open by binder 0x0098F1E0 |

- (a): the spelling counts come from `evidence/split_census.txt` (the current table plus landed selfs, with and without the unit's table
  changes). The tracker dry run agrees (`../UNITS/TFM/evidence/tracker_dry_run.txt`): stage 2 (NEW on top) has 0 moves, and
  base / stage 1 / stage 2 read 10 / 10 / 10, 4 / 4 / 4 and 3 / 2 / 2.
- (b): at each of the three addresses, the row's spelling equals the landed self character for character. 0x0042A34E is also bound
  by 0x004B9C10, 0x00464ACE by 0x00AA65A0, and 0x009902D0 by 0x0098EB20 after the unit. Each is a std spelling, so name_gate cannot
  read it as DEBT.
- R-WM4TFM-1: each split has its own line in `../DEBT.tsv` naming the binders that opened it. Their ports are F-WM4TFM-2 and
  F-WM4TFM-3.

## Other gates
- **Purity:** genuine, for the row and the test (`work/r2/purity.txt`).
- **pk_all `--leaf --addrs`:** 15 EQ, 69 NOADDR, 0 NEQ (`evidence/pk_0098e7d0.tsv`, identical to round 1).
  - Every reach-y copy is EQ: `_M_find` 0x0098FE70, `find` 0x009902D0, `_M_insert_overflow` 0x00464ACE.
  - The pick-any RemoveObjectFromPendingMap copy (`leafref n, reach n`) is EQ at 0x0098E770. It is the same COMDAT the unit's
    0x0098E770 owner emits.
  - The NOADDR copies are all `leafref n, reach n` (R524-1).
- **Definer link (`../UNITS/TFM/evidence/definer_link.txt`, objects rebuilt in round 2):**
  - Planted control stated first: 1 expected, 1 found. It is the out-of-line NoDuplicates 0x0098E770 (probe p1) beside this row's
    pick-any copy.
  - Real link with the unit's pick-any 0x0098E770: 0 new duplicates.
  - The other landed owners of this row's pick-any copies (0x0098FA70, 0x0098F570, 0x0098FF50, 0x00464ACE, 0x005178A0) define every shared symbol
    `Any`, both in their HEAD objects and in NEW.
- **Tracker:** stage 2 has 0 moves and 0 new splits. 0x0098E7D0 stays agree_pdb; it was already measured through binder 0x0098F090.
- **T3_PULL.tsv:** 1 line (nf340, 0x00464ACE, pull_and_restore). It is at line 2660 of T3_PORT_QUEUE.tsv, queue sha1
  `fbb0c3d0b3a6`; the line number moves as landings edit the queue.
- **Names:**
  - The self is in the PDB sets (Ego_r / FableWin).
  - Every callee and import is a PDB, std or landed spelling.
  - DESCRIPTIVE.tsv is empty.
  - CATALOG.tsv relabels the catalog entry to CThreadedFileManager::CloseAllStreamsForFile (F-WFM2P1-6).
