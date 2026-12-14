# g10: 48 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 48 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 47 landed, 1 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 110 rename lines over 61 addresses; 39 rows change their own symbol (`SELF_SYMBOLS.tsv` 41 lines, `RELABEL.tsv` 31, `LABELS.tsv` 39).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 3 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 50 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_std: 28
  - split_fixable -> agree_pdb: 8
  - split_unknown -> agree_descriptive: 3
  - standin -> agree_pdb: 3
  - split_unknown -> agree_pdb: 3
  - agree_unverified -> agree_std: 2
  - agree_unverified -> agree_pdb: 1
  - agree_std -> agree_pdb: 1
  - standin -> agree_std: 1
- 6 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (48 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 46 RELOCATION_MATCH, 2 MATCH; every test PASS.
- HEAD baseline: 46 RELOCATION_MATCH, 2 MATCH.
- objcmp HEAD object v new object: 48 of 48 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 147 EQ, 753 NOADDR, 0 NEQ (HEAD objects: 20 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 0 rows.
- apply_table --dry: {'delete': 56, 'add': 26}; {'delete': 56, 'add': 26} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=20 group_objs=48 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=145 LNK2005/LNK1169 lines=3 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 31 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (3, `DROPPED.tsv`)
- 0x00A15140 (respell/00a15140): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A76060 (respell/00a76060): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A792E0 (respell/00a792e0): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / remove); `CATALOG.tsv`.
