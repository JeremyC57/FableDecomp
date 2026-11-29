# NF501 hand-back (2026-11-29): the table-witness pass, the 0x00A01C10 fold pilot

Status: hand-back after the witness tool, its batches (w1, w2_witness, w3) and item 2. **Headline: pair-level `add` lines close 0 of the
253 open `_$E` rows; their datums are all in the table under another witness (R501-1).** Item 3: only the non-leaf callee check was built
(tools/nonleaf501.py); the `virtual ~X();` row edits and the implicit-~X route were not started (F501-7). Item 4 not started.

## Ground rules followed
- Read only in the repo, no git. Tracker = `tracker/ns501.py` (a git-free copy of the working-tree naming_status.py: NS_ROOT = repo read
  only, NS_OVERLAY for dry runs). Baseline re-taken after the coordinator's HEAD note (NF500 + HP6 + the ??_E tracker commit landed):
  agree_pdb 31,646, the same 253 open `_$E` no-datum rows.
- Locks owner NF501 on every compiled row (control 20, e253 253, bs sample 1000, 0x00A01C10, the 4 non-leaf control rows, 3 symbol-class
  rows); 0 held by another agent (HP7 held none); all released (0 NF501 owners at hand-back);
  every row's HEAD source passed clang -fsyntax-only in an earlier call (work/<tag>/pre.log; 7 of the 1000 failed and were not compiled).
  One heavy compile job at a time; every per-row compile under its own `timeout 900` (tools/drive.sh). LANDVERIFY_WORK in my folder.
  apply_table only with FABLE_ROOT = an overlay (the repo table is untouched: cmp equal). No rm (clean.py only).
- Departures (RHP4-7 / RHP5-8: recorded): (1) one foreground wait on the e253 compile, `while kill -0 ...; do read -t 20 < /dev/zero; done`
  under `timeout 200`: `read` on /dev/zero returns at once, so it was a busy spin of up to 200 s, not a quiet poll; (2) later waits used
  a background `tail --pid=<my pid> -f /dev/null` (no sleep, no spin) and a background chain that starts the next compile when the
  previous drive exits; (3) the bs sample's driver was stopped (kill of my own PID, its running child finished first) and restarted on a
  shuffled order of the rest, so a partial run is still a random sample; (4) one early `python3 -c "import naming_status"` from the repo
  without PYTHONDONTWRITEBYTECODE (the repo's __pycache__/naming_status pyc is dated 13:40:51, before that call, so it did not write;
  __pycache__ is untracked); (5) the derivation is reloc_identity.check, not nf.py `xr` (below).
- Baseline: tracker on the working tree at 13:57:04 (after the coordinator's HEAD note); `find -newer` that dump over the table, catalog,
  self_symbols, descriptive_names, rebuild/src/compiled, rebuild/include and naming_status.py found nothing changed before the w3 dry run.

## Item 1: the witness tool (tools/witness501.py; docstring = usage)
- `lock` / `pre` / `one` (one row: VC7.1 HEAD compile with recheck.py's leaf / flags / funclet rule and the catalog Compiler, then
  `reloc_identity.check(obj, leaf, retail, built)`) / `derive` (every pair against the table and the tracker self) / `control` /
  `grade_src`. Driver `tools/drive.sh <tag> <list>` (serial, `timeout 900` per row). Batch maker `tools/mkbatch501.py`, R498-2 verdicts
  `tools/eclose501.py`, `_$E` census `tools/eopen.py`, table apply with the proposed action `tools/apply_table_mw.py`, dry run
  `tracker/trackdry501.sh <name> <files...>` (APPLY=<apply tool>).
- **Why reloc_identity, not nf.py xr:** `xr` reports the retail dword at each relocation, i.e. symbol base + the object's addend
  (`mov ecx, offset g+4` reads as g+4). reloc_bindings.tsv was built by reloc_audit.py through reloc_identity.check, which subtracts the
  addend and skips `$SG` / `??_C` / section / `$L` / `__real` symbols. Positive control (work/ctl, 20 random witness rows with 3..12
  lines each): 87 of 87 of their table lines reproduced exactly (3 needed the `?A0x<hash>@` merge: the anonymous-namespace hash is
  build-path dependent, so the tool matches the table under the merged tag and never adds a line carrying its own hash).
- Classes per pair: `missing` (no (symbol, target) line: the only kind an `add` can fix), `other_witness` (the pair is there under another
  witness: apply_table rejects a second add as a dup), `same_witness`; self check per pair: `self` / `other_spelling` (R499-2: the
  symbol is not the target's self after norm() and the ?A0x merge) / `no_self` / `e_thunk_symbol`.

### The 253 open `_$E` rows (batch w1, w2_witness)
All 253 grade RELOCATION_MATCH. **The datum blind spot is witness-level, not pair-level: 0 of their datum pairs is missing from the table;
all 280 are there under another witness** (summary: batches/w1/DERIVE_e253_summary.txt). By leaf (eclose501, batches/w1/ECLOSE_e253.tsv):
| Leaf class | Rows | R498-2 own verdict (every leaf datum agree_pdb under its self) |
|---|---:|---|
| binds >= 1 datum | 149 | 28 closable; 121 blocked by the datum's status (standin 52, agree_std 24, split_fixable 21, split_unknown 11, agree_descriptive 11, agree_unverified 2) |
| thunk_only (`push _$E2 ; call atexit`) | 51 | no datum in the leaf (R501-2) |
| no C++ datum (C-named TU-local datums, callees only) | 53 | never counted by R498-2's data pattern (F501-3) |

- **batches/w1** (pair-level, `add`): 9 lines (5 CRetailTree Erase stand-in callees, 4 C-named ORIENTATION datums). Dry run
  (batches/w1/TRKCMP.txt): **0 closes; 5 surfaced splits** (0x007AE0E0 agree_std -> split_unknown; 0x0137CFD4, 0x0137CFEC, 0x013B8BCC,
  0x013B8BE4 agree_descriptive -> split_unknown), 4 more spellings at addresses already split_unknown, 0 other moves; apply_table 9 adds,
  0 misses, no new multi-target symbol. Held (HELD_LINES.tsv): 128 `_$E<n>` lines (R501-5), 54 file-static multi-target datum lines (R501-4).
- **batches/w2_witness** (witness-level, proposed action `add_witness`, R501-1): 28 lines, one per row whose every datum is agree_pdb.
  Dry run: **exactly those 28 standin -> agree_std (R498-2 done), 0 other moves**; eclose501 on the dry run: 28 true closes, 0 false
  closes (the own verdict reads each row's full compiled leaf, so the one-witness table cannot fake a close). Controls
  (batches/w2_witness/control): a stand-in datum witness line keeps 0x012245F0 open; a wrong datum spelling surfaces 0x013B83D0
  agree_pdb -> split_fixable and keeps 0x01219F00 open (27 closes).
- Simulating a witness line for every datum pair of the 253 (work/mw_lines.tsv, 152 lines) closes the same 28 and nothing else: the other
  124 lines are rows blocked by their datum's status, so w2 carries only the 28 that close.

### The blind spot over landed rows (batch w3, BLINDSPOT.md)
- Covered: the 253 `_$E` rows, and a random 1,000 of the 55,612 eligible landed rows (991 graded). Pair-level missing: 105 of 6,720 leaf
  relocations (85 rows); witness-level: 5,804 (86%). R499-2: 18 rows hide a split at an agree_pdb target; 128 rows are hidden binders
  (a wrong spelling recorded only under another witness). Rate ~40 rows a minute: a full pass is ~23 compile-hours.
- **batches/w3** (70 `add` lines from the sample; 20 held: 11 untracked targets, 6 stand-in symbols already bound elsewhere, which
  apply_table reports as new RELOC_CONFLICTs, 3 `_$E<n>`). Dry run (batches/w3/MOVES.txt, tools/movecls501.py): **0 closes; 27 surfaced
  splits** (17 agree_pdb -> split_fixable, 6 agree_std -> split_unknown, 2 agree_unverified, 2 agree_descriptive), 8 stand-in targets gain a
  second spelling, **2 `_$E` rows reopened** on purpose (0x0121A770, 0x0121EC60: their datum now shows its stand-in binder), 0 unexplained.
  apply_table: 70 adds, 0 misses, no new multi-target symbol. The 17 agree_pdb splits lower the done count by 17; by kind (SURFACED_KINDS.tsv) most are stand-in / made-up helper bindings, two (0x00519970, 0x00990A10) are template-instance pairs at one address (fold candidates, compile before calling them defects) and three bind another function name (identity questions).
- Non-leaf copies (item 3, bullet 2): tools/nonleaf501.py, with NF500's four rows as its control (0x00A12CC0 flags `??1CBaseClass`, 0x006A6B80
  clean, 0x00AC3E00's `??_GC3DClothPrimitive` DIFFER(40v30), 0x00A95FE0 clean). No row was changed.

## Item 2: 0x00A01C10 fold pilot: FOLD.md
Both PDB-named bodies compile to the same 52 bytes with the same relocations and grade RELOCATION_MATCH at 0x00A01C10 (strict leaf);
fold list + tracker patch: 1 move (split_pdb_multi -> split_fixable T1), control 0 moves (R501-3).

## Hand-back files
batches/w1, batches/w2_witness, batches/w3 (table-only: HAND_TABLE_CHANGES.tsv, HELD_LINES.tsv, TRKCMP.txt, apply.log, the PAIRS /
ECLOSE evidence; no row changes, so no land_scripted rows/ or RESULTS), BLINDSPOT.md, FOLD.md + fold/src (the measurement sources),
tracker/ (ns501.py, ns501_fold.py, naming_status_fold.patch, fold_list.tsv, run scripts, compare/), tools/, RULINGS_NEEDED.tsv,
FOLLOWUPS.tsv, CATALOG.tsv and DESCRIPTIVE.tsv (empty: no names changed). No retail or donor bytes in any file (one sha1 prefix in FOLD.md).
