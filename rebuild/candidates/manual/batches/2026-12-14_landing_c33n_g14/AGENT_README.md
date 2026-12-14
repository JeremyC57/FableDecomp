# g14: 31 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 31 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 30 landed, 1 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 55 rename lines over 38 addresses; 26 rows change their own symbol (`SELF_SYMBOLS.tsv` 29 lines, `RELABEL.tsv` 24, `LABELS.tsv` 26).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 11 lines; `DESCRIPTIVE.tsv` 11 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 25 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_std: 17
  - split_unknown -> agree_descriptive: 5
  - agree_unverified -> agree_std: 1
  - agree_descriptive -> agree_std: 1
  - standin -> agree_descriptive: 1
- 6 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (31 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 26 RELOCATION_MATCH, 5 MATCH; every test PASS.
- HEAD baseline: 26 RELOCATION_MATCH, 5 MATCH.
- objcmp HEAD object v new object: 31 of 31 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 136 EQ, 581 NOADDR, 0 NEQ (HEAD objects: 11 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 1 rows: 005b7049 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (5 BAD lines).
- apply_table --dry: {'delete': 28, 'add': 12}; {'delete': 28, 'add': 12} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=12 group_objs=31 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=145 LNK2005/LNK1169 lines=3 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 13 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (10, `DROPPED.tsv`)
- 0x006A3440 (respell/006a3440): PK: 4 gained copies not EQ and reachable
- 0x00C08D40 (respell/00c08d40): PK: 1 gained copies not EQ and reachable
- 0x00C1E500 (respell/00c1e500): PK: 1 gained copies not EQ and reachable
- 0x00C165A0 (respell/00c165a0): NAME: NO_DESCRIPTIVE at 00c0edf0: ??0CScriptHost@@QAE@PAX@Z
- 0x00C1E4D0 (respell/00c1e4d0): NAME: NO_DESCRIPTIVE at 0143bb14: ?g_lock_0143bb14@@3VPKCCriticalSection@@A
- 0x00C1E570 (respell/00c1e570): NAME: NO_DESCRIPTIVE at 0143bb14: ?g_lock_0143bb14@@3VPKCCriticalSection@@A
- 0x00C20370 (respell/00c20370): NAME: NO_DESCRIPTIVE at 00c256f0: ??8C3DVector@@QBIHABV0@@Z
- 0x00C2D9A0 (respell/00c2d9a0): NAME: NO_DESCRIPTIVE at 00c2d890: ?BytesToSeconds@CAudioFormat@@QAEMK@Z
- 0x004DB806 (rows/005ac10e/respell/004db806): TRACKER: NEW_SPLIT 004da225 standin -> split_unknown ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z (self) || ?_M_erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@J@std
- 0x006A2D40 (respell/006a2d40): TRACKER: NEW_SPLIT 006a2d40 agree_std -> split_unknown ??$swap@U?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@@std@@YIXAAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0@Z (self) || ?iter_swap@std@@YIXPAU?$pair@JV?$CInt

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
