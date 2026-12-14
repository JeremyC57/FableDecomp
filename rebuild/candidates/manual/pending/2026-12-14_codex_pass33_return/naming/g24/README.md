# g24: 35 landed rows respelt in place from Codex pass 33 units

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
- Tests: 35 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 0 rows come from units a selection table or note of the return cites; **35 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 41 rename lines over 41 addresses; 35 rows change their own symbol (`SELF_SYMBOLS.tsv` 35 lines, `RELABEL.tsv` 2, `LABELS.tsv` 35).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 0 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 36 status moves, none to a worse status, no new split, no address gains a spelling:
  - rtti_identified -> agree_pdb: 18
  - split_fixable -> agree_pdb: 14
  - agree_unverified -> agree_pdb: 2
  - split_unknown -> agree_std: 1
  - standin -> agree_pdb: 1
- 1 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (35 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 18 MATCH, 17 RELOCATION_MATCH; every test PASS.
- HEAD baseline: 18 MATCH, 17 RELOCATION_MATCH.
- objcmp HEAD object v new object: 35 of 35 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 23 EQ, 101 NOADDR, 0 NEQ (HEAD objects: 5 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 5 rows: 007088f0 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (5 BAD lines); 008601f0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00860290 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (3 BAD lines); 00860fd0 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (1 BAD lines); 008edbd0 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (3 BAD lines).
- apply_table --dry: {'delete': 2, 'add': 1}; {'delete': 2, 'add': 1} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=5 group_objs=35 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 1 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (5, `DROPPED.tsv`)
- 0x0070CC70 (rows/0070e2a0/respell/0070cc70): PK: 34 gained copies not EQ and reachable
- 0x0070FE30 (rows/0070e2a0/respell/0070fe30): PK: 34 gained copies not EQ and reachable
- 0x007108E0 (rows/0070e2a0/respell/007108e0): PK: 34 gained copies not EQ and reachable
- 0x00809970 (respell/00809970): PK: 4 gained copies not EQ and reachable
- 0x008E52F0 (respell/008e52f0): TRACKER: WORSE 012786a8 agree_descriptive -> - 

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
