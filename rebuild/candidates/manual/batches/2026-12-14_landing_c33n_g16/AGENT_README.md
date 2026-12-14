# g16: 36 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 21 leaf-only, 15 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 35 landed, 1 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 15 rename lines over 15 addresses; 12 rows change their own symbol (`SELF_SYMBOLS.tsv` 29 lines, `RELABEL.tsv` 10, `LABELS.tsv` 12).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 8 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 11 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_descriptive: 6
  - split_unknown -> split_fixable: 2
  - split_unknown -> agree_std: 2
  - standin -> agree_descriptive: 1
- 1 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (26 rows) or HEAD's own header verdict (10 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 28 RELOCATION_MATCH, 8 MATCH; every test PASS.
- HEAD baseline: 28 RELOCATION_MATCH, 8 MATCH.
- objcmp HEAD object v new object: 36 of 36 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 106 EQ, 377 NOADDR, 10 NEQ (HEAD objects: 10 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 11 rows: 006e7b80 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00737750 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 007398b0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00770e50 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines); 007badd0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 007bb660 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 007c7c40 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 007dcf90 new: GATE2 BAD (8 BAD lines) / head: GATE2 BAD (8 BAD lines); 009866c0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 009e97b0 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines); 00a01b10 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines).
- apply_table --dry: {'delete': 3, 'add': 2}; {'delete': 3, 'add': 2} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=2 group_objs=36 new: rc=145 LNK2005/LNK1169 lines=2 | head: rc=145 LNK2005/LNK1169 lines=2 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 5 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (4, `DROPPED.tsv`)
- 0x0099EBF0 (rows/00509a20/respell/0099ebf0): TEST: LINK_FAIL with the landed test and with the Codex test
- 0x00A10800 (respell/00a10800): NAME: NO_DESCRIPTIVE at 00a102b0: ?WordWrap_CanBreakLineAt@@YI_NPBG0@Z
- 0x00A3D380 (rows/0070e2a0/respell/00a3d380): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (9 BAD lines) / head: GATE2 BAD (11 BAD lines))
- 0x00A5B590 (respell/00a5b590): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (6 BAD lines) / head: GATE2 BAD (2 BAD lines))

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
