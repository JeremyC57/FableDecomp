# g17: 35 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 33 hybrid, 2 leaf-only.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 35 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 33 rename lines over 33 addresses; 32 rows change their own symbol (`SELF_SYMBOLS.tsv` 33 lines, `RELABEL.tsv` 32, `LABELS.tsv` 32).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 31 lines; `DESCRIPTIVE.tsv` 31 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 17 status moves, none to a worse status, no new split, no address gains a spelling:
  - standin -> agree_descriptive: 15
  - split_unknown -> split_fixable: 1
  - agree_unverified -> agree_descriptive: 1
- 0 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (34 rows) or HEAD's own header verdict (1 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 32 MATCH, 3 RELOCATION_MATCH; every test PASS.
- HEAD baseline: 32 MATCH, 3 RELOCATION_MATCH.
- objcmp HEAD object v new object: 35 of 35 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 8 EQ, 95 NOADDR, 5 NEQ (HEAD objects: 5 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 1 rows: 00af5090 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines).
- apply_table --dry: {'delete': 1, 'add': 1}; {'delete': 1, 'add': 1} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=1 group_objs=35 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=145 LNK2005/LNK1169 lines=18 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 0 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (5, `DROPPED.tsv`)
- 0x00C08B80 (respell/00c08b80): PK: 1 gained copies not EQ and reachable
- 0x00C08C50 (respell/00c08c50): PK: 1 gained copies not EQ and reachable
- 0x00C09110 (respell/00c09110): PK: 1 gained copies not EQ and reachable
- 0x00C09270 (respell/00c09270): PK: 1 gained copies not EQ and reachable
- 0x00C12CD0 (respell/00c12cd0): TRACKER: NEW_SPLIT 00c12940 agree_unverified -> split_unknown ?StartEvent@CSoundEventManager@@QAEPAUCSoundEvent@@JPBUCSoundPlayParameters@@JPAUCDriver@@PBUCPKVoiceParams@@PAJ@Z (self) || ?StartEvent@CSoundEventManager@@Q

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
