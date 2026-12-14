# g32: 28 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 28 leaf-only.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 28 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 0 rows come from units a selection table or note of the return cites; **28 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 0 rename lines over 0 addresses; 0 rows change their own symbol (`SELF_SYMBOLS.tsv` 27 lines, `RELABEL.tsv` 0, `LABELS.tsv` 0).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 0 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 0 status moves, none to a worse status, no new split, no address gains a spelling:
- 0 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (2 rows) or HEAD's own header verdict (26 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 21 RELOCATION_MATCH, 7 MATCH; every test PASS.
- HEAD baseline: 21 RELOCATION_MATCH, 7 MATCH.
- objcmp HEAD object v new object: 28 of 28 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 92 EQ, 87 NOADDR, 4 NEQ (HEAD objects: 4 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 22 rows: 00cddae0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00cdf360 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00cf0ce0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00cf0d00 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00cf4df0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00cf4e90 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00cf4ea0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00d373d0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00d37470 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00d37480 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00d374a0 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines); 00d728a0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines).
- apply_table --dry: {}; {} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=0 group_objs=28 new: rc=145 LNK2005/LNK1169 lines=10 | head: rc=145 LNK2005/LNK1169 lines=10 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 0 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (6, `DROPPED.tsv`)
- 0x00D99E40 (respell/00d99e40): PK: 1 NEQ copies (HEAD 0)
- 0x00D9E190 (respell/00d9e190): PK: 1 NEQ copies (HEAD 0)
- 0x00C45440 (respell/00c45440): NAME: NEW_IS_STANDIN at 00c45440: ?TransferAllFrom@CVtable_012b7ce8@@UAEXPAV?$PKCTRList@VCUnprovenListItem_012b4190@@@@@Z
- 0x00C454B0 (respell/00c454b0): NAME: NEW_IS_STANDIN at 00c454b0: ?IsEqual@CVtable_012b7ce8@@UBEHPBX0@Z
- 0x00C454D0 (respell/00c454d0): NAME: NEW_IS_STANDIN at 00c454d0: ?IsLess@CVtable_012b7ce8@@UBEHPBX0@Z
- 0x00CB38E0 (respell/00cb38e0): TRACKER: NEW_SPLIT 013ac748 agree_unverified -> split_unknown ?g_bVerticalCand@@3_NA (00cb37a0) || _g_bVerticalCand (00cb38e0)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
