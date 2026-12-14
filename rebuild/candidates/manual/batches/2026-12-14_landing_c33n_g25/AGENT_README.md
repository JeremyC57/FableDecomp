# g25: 21 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 21 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 21 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 0 rows come from units a selection table or note of the return cites; **21 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 25 rename lines over 24 addresses; 19 rows change their own symbol (`SELF_SYMBOLS.tsv` 20 lines, `RELABEL.tsv` 7, `LABELS.tsv` 19).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 2 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 1 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 22 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_fixable -> agree_pdb: 7
  - rtti_identified -> agree_pdb: 6
  - standin -> agree_pdb: 3
  - split_unknown -> agree_std: 3
  - agree_descriptive -> agree_pdb: 2
  - agree_unverified -> agree_pdb: 1
- 0 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (21 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 11 MATCH, 10 RELOCATION_MATCH; every test PASS.
- HEAD baseline: 11 MATCH, 10 RELOCATION_MATCH.
- objcmp HEAD object v new object: 21 of 21 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 6 EQ, 46 NOADDR, 0 NEQ (HEAD objects: 0 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 2 rows: 00df9b50 new: GATE2 BAD (1 BAD lines) / head: GATE2 OK (0 BAD lines); 00f27680 new: GATE2 BAD (1 BAD lines) / head: GATE2 OK (0 BAD lines).
- apply_table --dry: {'delete': 3, 'rewitness': 1, 'add': 2}; {'delete': 3, 'rewitness': 1, 'add': 2} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=4 group_objs=21 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 5 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (19, `DROPPED.tsv`)
- 0x00A2E960 (rows/00509a20/respell/00a2e960): TEST: LINK_FAIL with the landed test and with the Codex test
- 0x00A256F0 (rows/00509a20/respell/00a256f0): PK: 35 gained copies not EQ and reachable
- 0x00A3A360 (respell/00a3a360): PK: 6 gained copies not EQ and reachable
- 0x00A86100 (respell/00a86100): PK: 1 NEQ copies (HEAD 0)
- 0x00A15140 (respell/00a15140): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A472F0 (respell/00a472f0): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A75C20 (respell/00a75c20): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A75CA0 (respell/00a75ca0): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A75CE0 (respell/00a75ce0): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A75D20 (respell/00a75d20): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A75D60 (respell/00a75d60): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A76060 (respell/00a76060): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A76770 (respell/00a76770): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A770B0 (respell/00a770b0): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A78B20 (respell/00a78b20): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A792E0 (respell/00a792e0): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A79B30 (respell/00a79b30): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A7CB50 (respell/00a7cb50): TRACKER: NEW_SPLIT 013d2d2c agree_unverified -> split_fixable ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (00a15140) || ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (012243d0)
- 0x00A76340 (respell/00a76340): MULTI_TARGET: ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A would be bound at two addresses

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
