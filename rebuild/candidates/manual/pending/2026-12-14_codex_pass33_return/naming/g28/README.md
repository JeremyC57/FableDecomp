# g28: 32 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 21 hybrid, 11 leaf-only.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 32 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 3 rows come from units a selection table or note of the return cites; **29 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 35 rename lines over 26 addresses; 20 rows change their own symbol (`SELF_SYMBOLS.tsv` 25 lines, `RELABEL.tsv` 19, `LABELS.tsv` 20).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 1 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 1 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 22 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_std: 10
  - standin -> agree_std: 8
  - split_unknown -> agree_descriptive: 1
  - agree_unverified -> agree_std: 1
  - split_unknown -> split_fixable: 1
  - standin -> agree_unverified: 1
- 0 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (27 rows) or HEAD's own header verdict (5 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 25 RELOCATION_MATCH, 7 MATCH; every test PASS.
- HEAD baseline: 25 RELOCATION_MATCH, 7 MATCH.
- objcmp HEAD object v new object: 32 of 32 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 40 EQ, 170 NOADDR, 8 NEQ (HEAD objects: 9 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 4 rows: 0043f6c0 new: GATE2 BAD (4 BAD lines) / head: GATE2 BAD (4 BAD lines); 004a9730 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines); 004bdb40 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 004c2dd0 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines).
- apply_table --dry: {'delete': 2, 'rewitness': 1, 'add': 6}; {'delete': 2, 'rewitness': 1, 'add': 6} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=6 group_objs=32 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=145 LNK2005/LNK1169 lines=6 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 16 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (8, `DROPPED.tsv`)
- 0x00C1E4D0 (respell/00c1e4d0): NAME: NO_DESCRIPTIVE at 0143bb14: ?g_lock_0143bb14@@3VPKCCriticalSection@@A
- 0x00C1E570 (respell/00c1e570): NAME: NO_DESCRIPTIVE at 0143bb14: ?g_lock_0143bb14@@3VPKCCriticalSection@@A
- 0x00C72AF0 (respell/00c72af0): NAME: NO_DESCRIPTIVE at 00c71f10: ?SetPitchProperties@CAudioSource@@QAEXPBUSPitchProperties@@_J@Z
- 0x00C72E00 (respell/00c72e00): NAME: NO_DESCRIPTIVE at 00c71f10: ?SetPitchProperties@CAudioSource@@QAEXPBUSPitchProperties@@_J@Z
- 0x004B4AA0 (respell/004b4aa0): TRACKER: NEW_SPLIT 004b1340 agree_unverified -> split_fixable ?IsActiveQuestBetweenQuestStartAndFinishScreensInRegion@CQuestManager@@QAE_NABVCCharString@@@Z (self) || ?IsActiveQuestBetweenQuestStartAndFinishScreensInRegi
- 0x00C1D820 (respell/00c1d820): TRACKER: NEW_SPLIT 00c1d820 agree_descriptive -> split_unknown ?GetFirstBlock@CStreamedSample@@QAEKXZ (00c1d8c0,self) || ?GetRemainingTimeSeconds@CScriptModuleTimer@@QAEKXZ (00c1d950)
- 0x00C1D8C0 (respell/00c1d8c0): TRACKER: NEW_SPLIT 00c1d820 agree_descriptive -> split_unknown ?GetFirstBlock@CStreamedSample@@QAEKXZ (00c1d8c0,self) || ?GetRemainingTimeSeconds@CScriptModuleTimer@@QAEKXZ (00c1d950)
- 0x00447AB0 (rows/00446ef0/respell/00447ab0): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (2 BAD lines) / head: GATE2 BAD (2 BAD lines))

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
