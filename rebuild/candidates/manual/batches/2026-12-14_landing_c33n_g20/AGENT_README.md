# g20: 26 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 23 hybrid, 3 leaf-only.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 26 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 23 rename lines over 23 addresses; 23 rows change their own symbol (`SELF_SYMBOLS.tsv` 24 lines, `RELABEL.tsv` 18, `LABELS.tsv` 23).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 23 lines; `DESCRIPTIVE.tsv` 23 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 19 status moves, none to a worse status, no new split, no address gains a spelling:
  - standin -> agree_descriptive: 11
  - split_unknown -> agree_descriptive: 6
  - agree_unverified -> agree_descriptive: 2
- 0 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (24 rows) or HEAD's own header verdict (2 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 13 MATCH, 13 RELOCATION_MATCH; every test PASS.
- HEAD baseline: 13 MATCH, 13 RELOCATION_MATCH.
- objcmp HEAD object v new object: 26 of 26 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 0 EQ, 5 NOADDR, 0 NEQ (HEAD objects: 0 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 1 rows: 00c27af0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines).
- apply_table --dry: {}; {} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=0 group_objs=26 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 0 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (14, `DROPPED.tsv`)
- 0x00C2B030 (respell/00c2b030): PK: 1 gained copies not EQ and reachable
- 0x00C2AD20 (respell/00c2ad20): NAME: NEW_IS_STANDIN at 00c2ad20: ?MorphToArray@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEXXZ
- 0x00C2AD30 (respell/00c2ad30): NAME: NEW_IS_STANDIN at 00c2ad30: ?MorphToTree@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEXXZ
- 0x00C2AD40 (respell/00c2ad40): NAME: NEW_IS_STANDIN at 00c2ad40: ?Find@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEPAVCUnprovenListItem_012b4190@@PBV2@@Z
- 0x00C2AD60 (respell/00c2ad60): NAME: NEW_IS_STANDIN at 00c2ad60: ?Remove@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEXPAVCUnprovenListItem_012b4190@@@Z
- 0x00C2AD80 (respell/00c2ad80): NAME: NEW_IS_STANDIN at 00c2ad80: ?Add@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEXPAVCUnprovenListItem_012b4190@@@Z
- 0x00C2B090 (respell/00c2b090): NAME: NEW_IS_STANDIN at 00c2b090: ?Visit@CParam_012b4250@@UAEXPAX@Z
- 0x00C45120 (respell/00c45120): NAME: NEW_IS_STANDIN at 00c45120: ?MorphToArray@?$PKCTRList@VCUnprovenListItem_012b7bc8@@@@UAEXXZ
- 0x00C45130 (respell/00c45130): NAME: NEW_IS_STANDIN at 00c45130: ?MorphToTree@?$PKCTRList@VCUnprovenListItem_012b7bc8@@@@UAEXXZ
- 0x00C26410 (respell/00c26410): TRACKER: NEW_SPLIT 00c26410 agree_unverified -> split_unknown ?AddUsers@CStreamBuffer@@QAEXPAUCPanel@@J@Z (00c20950) || ?AddUsers@CStreamBuffer@@QAEXPAUCSoundEventManager@@J@Z (self)
- 0x00C26480 (respell/00c26480): TRACKER: NEW_SPLIT 00c26480 agree_unverified -> split_unknown ?RemoveUsers@CStreamBuffer@@QAEXPAUCPanel@@J@Z (00c209c0) || ?RemoveUsers@CStreamBuffer@@QAEXPAUCSoundEventManager@@J@Z (self)
- 0x00C29D00 (respell/00c29d00): NOT_SAME after the merge: objcmp NO_OBJECT
- 0x00C29D60 (respell/00c29d60): NOT_SAME after the merge: objcmp NO_OBJECT
- 0x00C29D90 (respell/00c29d90): NOT_SAME after the merge: objcmp NO_OBJECT

## Descriptive names replaced by other descriptive names (`DESCRIPTIVE.tsv` replace lines)

One address, one registry line: each of these addresses already has a best-guess name in `descriptive_names.tsv`; the group replaces it.
Per line: the registry spelling, the new spelling with Codex's basis and note, the class tokens that change, and where the old class is
still named after this group (table / self lines the group does not touch, landed sources outside the group).

- **0x00C28220**: `?MoveResource@PKCHandleBasedMemoryPool@@MAEXPAXJ00K@Z` -> `?MoveResource@PKCHandleBasedMemoryPool@@UAEXPAXJ00K@Z` (style). Slot zero of 012B4098 calls the memmove import with destination, source and length. Use the existing public shared declaration. The old local declaration used protected access. Neither private library access choice is PDB-proven. The controlled import checks overlapping and zero-length moves. (Codex pass 33 DESCRIPTIVE.tsv)
  - same class; only the member name or signature changes

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
