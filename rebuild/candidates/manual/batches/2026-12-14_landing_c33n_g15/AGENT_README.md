# g15: 36 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 22 hybrid, 14 leaf-only.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 35 landed, 1 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 28 rename lines over 23 addresses; 16 rows change their own symbol (`SELF_SYMBOLS.tsv` 29 lines, `RELABEL.tsv` 16, `LABELS.tsv` 16).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 14 lines; `DESCRIPTIVE.tsv` 12 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 1 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 14 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_descriptive: 4
  - split_unknown -> agree_std: 3
  - agree_unverified -> agree_descriptive: 3
  - standin -> agree_descriptive: 2
  - standin -> agree_std: 1
  - split_unknown -> split_fixable: 1
- 3 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (27 rows) or HEAD's own header verdict (9 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 29 RELOCATION_MATCH, 7 MATCH; every test PASS.
- HEAD baseline: 29 RELOCATION_MATCH, 7 MATCH.
- objcmp HEAD object v new object: 36 of 36 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 29 EQ, 160 NOADDR, 11 NEQ (HEAD objects: 16 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 3 rows: 00485d30 new: GATE2 BAD (4 BAD lines) / head: GATE2 BAD (4 BAD lines); 004a96f0 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines); 004abe90 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines).
- apply_table --dry: {'delete': 8, 'rewitness': 1, 'add': 9}; {'delete': 8, 'rewitness': 1, 'add': 9} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=7 group_objs=36 new: rc=145 LNK2005/LNK1169 lines=2 | head: rc=145 LNK2005/LNK1169 lines=4 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 4 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (4, `DROPPED.tsv`)
- 0x005BA765 (rows/005b9641/respell/005ba765): TEST: LINK_FAIL with the landed test and with the Codex test
- 0x005BA778 (rows/005b9641/respell/005ba778): TEST: LINK_FAIL with the landed test and with the Codex test
- 0x00C72AF0 (respell/00c72af0): NAME: NO_DESCRIPTIVE at 00c71f10: ?SetPitchProperties@CAudioSource@@QAEXPBUSPitchProperties@@_J@Z
- 0x00C72E00 (respell/00c72e00): NAME: NO_DESCRIPTIVE at 00c71f10: ?SetPitchProperties@CAudioSource@@QAEXPBUSPitchProperties@@_J@Z

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
