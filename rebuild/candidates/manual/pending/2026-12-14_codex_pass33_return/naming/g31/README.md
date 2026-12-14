# g31: 16 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 16 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 16 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 16 rows come from units a selection table or note of the return cites; **0 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 0 rename lines over 0 addresses; 0 rows change their own symbol (`SELF_SYMBOLS.tsv` 0 lines, `RELABEL.tsv` 0, `LABELS.tsv` 0).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 0 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 0 status moves, none to a worse status, no new split, no address gains a spelling:
- 0 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (16 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 11 MATCH, 5 RELOCATION_MATCH; every test PASS.
- HEAD baseline: 11 MATCH, 5 RELOCATION_MATCH.
- objcmp HEAD object v new object: 16 of 16 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 0 EQ, 0 NOADDR, 0 NEQ (HEAD objects: 0 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 0 rows.
- apply_table --dry: {}; {} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=0 group_objs=16 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 0 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (24, `DROPPED.tsv`)
- 0x00C29D00 (respell/00c29d00): NOT_SAME after the merge: objcmp NO_OBJECT
- 0x00C29D60 (respell/00c29d60): NOT_SAME after the merge: objcmp NO_OBJECT
- 0x00C29D90 (respell/00c29d90): NOT_SAME after the merge: objcmp NO_OBJECT
- 0x00C2B030 (respell/00c2b030): PK: 1 gained copies not EQ and reachable
- 0x00C2AD20 (respell/00c2ad20): NAME: NEW_IS_STANDIN at 00c2ad20: ?MorphToArray@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEXXZ
- 0x00C2AD30 (respell/00c2ad30): NAME: NEW_IS_STANDIN at 00c2ad30: ?MorphToTree@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEXXZ
- 0x00C2AD40 (respell/00c2ad40): NAME: NEW_IS_STANDIN at 00c2ad40: ?Find@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEPAVCUnprovenListItem_012b4190@@PBV2@@Z
- 0x00C2AD60 (respell/00c2ad60): NAME: NEW_IS_STANDIN at 00c2ad60: ?Remove@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEXPAVCUnprovenListItem_012b4190@@@Z
- 0x00C2AD80 (respell/00c2ad80): NAME: NEW_IS_STANDIN at 00c2ad80: ?Add@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEXPAVCUnprovenListItem_012b4190@@@Z
- 0x00C2B090 (respell/00c2b090): NAME: NEW_IS_STANDIN at 00c2b090: ?Visit@CParam_012b4250@@UAEXPAX@Z
- 0x00C2D920 (respell/00c2d920): NAME: NO_DESCRIPTIVE at 00c2d800: ?BytesToSamples@CAudioFormat@@QAEKK@Z
- 0x00C2D9A0 (respell/00c2d9a0): NAME: NO_DESCRIPTIVE at 00c2d890: ?BytesToSeconds@CAudioFormat@@QAEMK@Z
- 0x00C45120 (respell/00c45120): NAME: NEW_IS_STANDIN at 00c45120: ?MorphToArray@?$PKCTRList@VCUnprovenListItem_012b7bc8@@@@UAEXXZ
- 0x00C45130 (respell/00c45130): NAME: NEW_IS_STANDIN at 00c45130: ?MorphToTree@?$PKCTRList@VCUnprovenListItem_012b7bc8@@@@UAEXXZ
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

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
