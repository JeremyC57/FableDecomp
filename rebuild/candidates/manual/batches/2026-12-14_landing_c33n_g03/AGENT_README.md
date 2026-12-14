# g03: 36 landed rows respelt in place from Codex pass 33 units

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

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 64 rename lines over 40 addresses; 31 rows change their own symbol (`SELF_SYMBOLS.tsv` 34 lines, `RELABEL.tsv` 20, `LABELS.tsv` 30).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 1 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 36 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_fixable -> agree_pdb: 19
  - split_unknown -> agree_pdb: 12
  - split_unknown -> split_fixable: 2
  - agree_descriptive -> agree_pdb: 1
  - standin -> agree_pdb: 1
  - rtti_identified -> agree_pdb: 1
- 2 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (36 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 30 RELOCATION_MATCH, 6 MATCH; every test PASS.
- HEAD baseline: 30 RELOCATION_MATCH, 6 MATCH.
- objcmp HEAD object v new object: 36 of 36 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 38 EQ, 201 NOADDR, 0 NEQ (HEAD objects: 5 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 2 rows: 007e30a0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00a12cc0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines).
- apply_table --dry: {'delete': 29, 'add': 18}; {'delete': 29, 'add': 18} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=9 group_objs=36 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 4 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (4, `DROPPED.tsv`)
- 0x0070CAD0 (rows/0070e2a0/respell/0070cad0): PK: 35 gained copies not EQ and reachable
- 0x008A80F0 (respell/008a80f0): PK: 2 gained copies not EQ and reachable
- 0x00A3BE70 (rows/0070e2a0/respell/00a3be70): PK: 35 gained copies not EQ and reachable
- 0x00989BF0 (respell/00989bf0): NAME: NO_DESCRIPTIVE at 013bc3b0: ?ps_constants@?4??UpdatePixelShaderConstants@CShaderRenderManager@@AAEXXZ@4PAVC4DVector@@A

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / remove); `CATALOG.tsv`.
