# g09: 36 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 36 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 33 landed, 3 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 36 rows come from units a selection table or note of the return cites; **0 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 63 rename lines over 40 addresses; 23 rows change their own symbol (`SELF_SYMBOLS.tsv` 28 lines, `RELABEL.tsv` 12, `LABELS.tsv` 23).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 2 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 8 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 26 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_fixable -> agree_pdb: 9
  - split_unknown -> agree_std: 5
  - agree_unverified -> agree_pdb: 3
  - split_unknown -> split_fixable: 2
  - split_unknown -> agree_pdb: 2
  - split_unknown -> agree_descriptive: 2
  - standin -> agree_pdb: 1
  - standin -> agree_std: 1
  - standin -> agree_unverified: 1
- 10 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (36 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 30 RELOCATION_MATCH, 6 MATCH; every test PASS.
- HEAD baseline: 30 RELOCATION_MATCH, 6 MATCH.
- objcmp HEAD object v new object: 36 of 36 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 50 EQ, 260 NOADDR, 1 NEQ (HEAD objects: 3 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 1 rows: 004bda30 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines).
- apply_table --dry: {'delete': 28, 'rewitness': 8, 'add': 12}; {'delete': 28, 'rewitness': 8, 'add': 12} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=15 group_objs=36 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 6 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (5, `DROPPED.tsv`)
- 0x005FC0C0 (respell/005fc0c0): PK: 3 NEQ copies (HEAD 0)
- 0x006178F0 (rows/00605ce0/respell/006178f0): PK: 3 NEQ copies (HEAD 0)
- 0x0089AC80 (respell/0089ac80): PK: 3 NEQ copies (HEAD 0)
- 0x008A9AE0 (respell/008a9ae0): PK: 3 NEQ copies (HEAD 2)
- 0x005D94B0 (rows/005ac10e/respell/005d94b0): TRACKER: NEW_SPLIT 013b8bc8 agree_descriptive -> split_fixable ?MostRecentDefIndexCached@CTCInventoryItem@@0JA (005d94b0) || ?s_CachedDefIndex@CTCInventoryItem@@2JA (005d9320)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
