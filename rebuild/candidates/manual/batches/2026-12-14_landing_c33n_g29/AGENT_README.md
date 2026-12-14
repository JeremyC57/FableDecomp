# g29: 34 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 23 leaf-only, 11 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 34 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 0 rows come from units a selection table or note of the return cites; **34 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 13 rename lines over 13 addresses; 8 rows change their own symbol (`SELF_SYMBOLS.tsv` 21 lines, `RELABEL.tsv` 8, `LABELS.tsv` 8).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 0 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 9 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_std: 8
  - agree_unverified -> agree_std: 1
- 3 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (21 rows) or HEAD's own header verdict (13 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 30 RELOCATION_MATCH, 4 MATCH; every test PASS.
- HEAD baseline: 30 RELOCATION_MATCH, 4 MATCH.
- objcmp HEAD object v new object: 34 of 34 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 52 EQ, 315 NOADDR, 23 NEQ (HEAD objects: 25 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 7 rows: 005ea9b0 new: GATE2 BAD (4 BAD lines) / head: GATE2 BAD (4 BAD lines); 006e7b40 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines); 006e7b60 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines); 006fed30 new: GATE2 BAD (6 BAD lines) / head: GATE2 BAD (6 BAD lines); 0074a1e0 new: GATE2 OK (1 BAD lines) / head: GATE2 OK (1 BAD lines); 007ee270 new: GATE2 BAD (4 BAD lines) / head: GATE2 BAD (4 BAD lines); 009041a0 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines).
- apply_table --dry: {'delete': 4, 'add': 2}; {'delete': 4, 'add': 2} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=4 group_objs=34 new: rc=145 LNK2005/LNK1169 lines=2 | head: rc=145 LNK2005/LNK1169 lines=2 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 5 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (6, `DROPPED.tsv`)
- 0x0083B7F0 (respell/0083b7f0): PK: 1 gained copies not EQ and reachable
- 0x006A2D40 (respell/006a2d40): TRACKER: NEW_SPLIT 006a2d40 agree_std -> split_unknown ??$swap@U?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@@std@@YIXAAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0@Z (self) || ?iter_swap@std@@YIXPAU?$pair@JV?$CInt
- 0x00799350 (rows/00752b00/respell/00799350): TRACKER: WORSE 012305a0 agree_unverified -> - 
- 0x005D9B50 (rows/005ac10e/respell/005d9b50): TRACKER: NEW_SPLIT 013b8c18 agree_descriptive -> split_fixable ?MostRecentInventoryItemDef@CTCInventoryItem@@0V?$CDefPointer@$$CBVCInventoryItemDef@@@@A (005d9b50) || ?s_CachedItemDef@CTCInventoryItem@@2V?$CDefPointer@$$
- 0x005177E0 (respell/005177e0): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines))
- 0x0099BE70 (rows/005ac10e/respell/0099be70): LINK: LNK2005 ?UnassignString@CWideString@@IAEXXZ defined in 0099be70.obj and 0099b8d0.obj (HEAD link has no such duplicate)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
