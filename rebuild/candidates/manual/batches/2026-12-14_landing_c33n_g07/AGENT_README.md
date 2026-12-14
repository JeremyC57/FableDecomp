# g07: 35 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 35 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 34 landed, 1 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 78 rename lines over 46 addresses; 25 rows change their own symbol (`SELF_SYMBOLS.tsv` 29 lines, `RELABEL.tsv` 19, `LABELS.tsv` 25).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 0 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 10 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 27 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_pdb: 8
  - split_fixable -> agree_pdb: 6
  - split_unknown -> agree_std: 6
  - agree_unverified -> agree_pdb: 2
  - standin -> agree_pdb: 2
  - split_unknown -> split_fixable: 1
  - split_pdb_multi -> split_fixable: 1
  - agree_unverified -> agree_std: 1
- 7 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (35 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 32 RELOCATION_MATCH, 3 MATCH; every test PASS.
- HEAD baseline: 32 RELOCATION_MATCH, 3 MATCH.
- objcmp HEAD object v new object: 35 of 35 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 65 EQ, 245 NOADDR, 0 NEQ (HEAD objects: 11 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 7 rows: 00624dc0 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (4 BAD lines); 00d1cbd0 new: GATE2 BAD (1 BAD lines) / head: GATE2 OK (0 BAD lines); 00d246c0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (7 BAD lines); 00d61c00 new: GATE2 BAD (1 BAD lines) / head: GATE2 OK (0 BAD lines); 00d80c00 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00dbeb20 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00dc21f0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (7 BAD lines).
- apply_table --dry: {'delete': 30, 'rewitness': 10, 'add': 16}; {'delete': 30, 'rewitness': 10, 'add': 16} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=20 group_objs=35 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=145 LNK2005/LNK1169 lines=2 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 7 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (7, `DROPPED.tsv`)
- 0x006250B0 (rows/006224c0/respell/006250b0): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines))
- 0x00630350 (rows/006224c0/respell/00630350): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (1 BAD lines))
- 0x00D37530 (respell/00d37530): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (48 BAD lines))
- 0x00D45060 (respell/00d45060): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (4 BAD lines))
- 0x005BC988 (rows/005a94bd/respell/005bc988): MULTI_TARGET: ?GetHighlightedItem@CCategory@NInventory@@QBEJXZ would be bound at two addresses
- 0x005BCAE3 (rows/005a94bd/respell/005bcae3): MULTI_TARGET: ?GetHighlightedItem@CCategory@NInventory@@QBEJXZ would be bound at two addresses
- 0x00CDBF70 (respell/00cdbf70): PK: 2 gained copies not EQ and reachable

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
