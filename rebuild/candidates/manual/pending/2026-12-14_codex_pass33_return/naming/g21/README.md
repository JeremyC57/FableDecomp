# g21: 14 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 12 leaf-only, 2 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 14 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 4 rename lines over 4 addresses; 0 rows change their own symbol (`SELF_SYMBOLS.tsv` 13 lines, `RELABEL.tsv` 0, `LABELS.tsv` 0).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 0 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 0 status moves, none to a worse status, no new split, no address gains a spelling:
- 0 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (6 rows) or HEAD's own header verdict (8 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 12 RELOCATION_MATCH, 2 MATCH; every test PASS.
- HEAD baseline: 12 RELOCATION_MATCH, 2 MATCH.
- objcmp HEAD object v new object: 14 of 14 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 33 EQ, 44 NOADDR, 0 NEQ (HEAD objects: 0 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 9 rows: 00cf0c40 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00cfbce0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00d71980 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00d71a20 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00db1db0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00dc0090 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00dc0150 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00f27650 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00f35b40 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines).
- apply_table --dry: {}; {} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=1 group_objs=14 new: rc=145 LNK2005/LNK1169 lines=3 | head: rc=145 LNK2005/LNK1169 lines=3 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 0 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (15, `DROPPED.tsv`)
- 0x00C45220 (respell/00c45220): PK: 1 gained copies not EQ and reachable
- 0x00C45140 (respell/00c45140): NAME: NEW_IS_STANDIN at 00c45140: ?Find@?$PKCTRList@VCUnprovenListItem_012b7bc8@@@@UAEPAVCUnprovenListItem_012b7bc8@@PBV2@@Z
- 0x00C45160 (respell/00c45160): NAME: NEW_IS_STANDIN at 00c45160: ?Remove@?$PKCTRList@VCUnprovenListItem_012b7bc8@@@@UAEXPAVCUnprovenListItem_012b7bc8@@@Z
- 0x00C45180 (respell/00c45180): NAME: NEW_IS_STANDIN at 00c45180: ?Add@?$PKCTRList@VCUnprovenListItem_012b7bc8@@@@UAEXPAVCUnprovenListItem_012b7bc8@@@Z
- 0x00C45280 (respell/00c45280): NAME: NEW_IS_STANDIN at 00c45280: ?Visit@CParam_012b7c08@@UAEXPAX@Z
- 0x00C452F0 (respell/00c452f0): NAME: NEW_IS_STANDIN at 00c452f0: ?TransferAllFrom@CVtable_012b7ca0@@UAEXPAV?$PKCTRList@VCUnprovenListItem_012b7bc8@@@@@Z
- 0x00C45360 (respell/00c45360): NAME: NEW_IS_STANDIN at 00c45360: ?FindByKey@CVtable_012b7ca0@@UAEPAVCUnprovenListItem_012b7bc8@@PBX@Z
- 0x00C45380 (respell/00c45380): NAME: NEW_IS_STANDIN at 00c45380: ?IsEqual@CVtable_012b7ca0@@UBEHPBX0@Z
- 0x00C453A0 (respell/00c453a0): NAME: NEW_IS_STANDIN at 00c453a0: ?IsLess@CVtable_012b7ca0@@UBEHPBX0@Z
- 0x00C453C0 (respell/00c453c0): NAME: NEW_IS_STANDIN at 00c453c0: ?IsKeyEqual@CVtable_012b7ca0@@UBEHPBX0@Z
- 0x00C453E0 (respell/00c453e0): NAME: NEW_IS_STANDIN at 00c453e0: ?IsKeyLess@CVtable_012b7ca0@@UBEHPBX0@Z
- 0x00C45440 (respell/00c45440): NAME: NEW_IS_STANDIN at 00c45440: ?TransferAllFrom@CVtable_012b7ce8@@UAEXPAV?$PKCTRList@VCUnprovenListItem_012b4190@@@@@Z
- 0x00C454B0 (respell/00c454b0): NAME: NEW_IS_STANDIN at 00c454b0: ?IsEqual@CVtable_012b7ce8@@UBEHPBX0@Z
- 0x00C454D0 (respell/00c454d0): NAME: NEW_IS_STANDIN at 00c454d0: ?IsLess@CVtable_012b7ce8@@UBEHPBX0@Z
- 0x00D71B30 (respell/00d71b30): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (00d71b30) || ?NullString@CScriptThing@@2VCCharString@@A (00e39140)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
