# g05: 32 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 32 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 31 landed, 1 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 90 rename lines over 54 addresses; 26 rows change their own symbol (`SELF_SYMBOLS.tsv` 28 lines, `RELABEL.tsv` 21, `LABELS.tsv` 26).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 0 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 42 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_fixable -> agree_pdb: 18
  - split_unknown -> agree_pdb: 10
  - split_unknown -> agree_std: 6
  - split_unknown -> split_fixable: 4
  - agree_unverified -> agree_pdb: 2
  - standin -> agree_pdb: 2
- 9 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (32 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 31 RELOCATION_MATCH, 1 MATCH; every test PASS.
- HEAD baseline: 31 RELOCATION_MATCH, 1 MATCH.
- objcmp HEAD object v new object: 32 of 32 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 33 EQ, 189 NOADDR, 0 NEQ (HEAD objects: 11 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 1 rows: 0059ec48 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (5 BAD lines).
- apply_table --dry: {'delete': 52, 'add': 25}; {'delete': 52, 'add': 25} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=26 group_objs=32 new: rc=145 LNK2005/LNK1169 lines=3 | head: rc=145 LNK2005/LNK1169 lines=6 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 4 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (8, `DROPPED.tsv`)
- 0x005B1C18 (rows/005ac10e/respell/005b1c18): TRACKER: NEW_SPLIT 005b1904 standin -> split_unknown ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z (self) || ?_M_erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pa
- 0x005B1C41 (rows/005ac10e/respell/005b1c41): TRACKER: NEW_SPLIT 005b1931 standin -> split_unknown ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z (self) || ?_M_erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCL
- 0x00656B1B (respell/00656b1b): TRACKER: NEW_SPLIT 0125a444 agree_std -> split_fixable ??_7CQuestInfoElementBar@@6B@ (0064a450) || ??_7CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@6B@ (00656b1b)
- 0x0047E07F (respell/0047e07f): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (4 BAD lines) / head: GATE2 BAD (2 BAD lines))
- 0x0064A515 (respell/0064a515): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (1 BAD lines))
- 0x00656BA2 (respell/00656ba2): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (1 BAD lines))
- 0x00656BD8 (respell/00656bd8): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (1 BAD lines))
- 0x00656CAA (respell/00656caa): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines))

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / remove); `CATALOG.tsv`.
