# g11: 28 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 28 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 27 landed, 1 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 43 rename lines over 19 addresses; 15 rows change their own symbol (`SELF_SYMBOLS.tsv` 19 lines, `RELABEL.tsv` 14, `LABELS.tsv` 15).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 12 lines; `DESCRIPTIVE.tsv` 8 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 14 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_std: 7
  - split_unknown -> agree_descriptive: 4
  - split_fixable -> agree_pdb: 1
  - standin -> agree_std: 1
  - standin -> agree_unverified: 1
- 3 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (28 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 26 RELOCATION_MATCH, 2 MATCH; every test PASS.
- HEAD baseline: 26 RELOCATION_MATCH, 2 MATCH.
- objcmp HEAD object v new object: 28 of 28 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 48 EQ, 237 NOADDR, 0 NEQ (HEAD objects: 7 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 3 rows: 007fede0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00c1e260 new: GATE2 BAD (1 BAD lines) / head: GATE2 OK (0 BAD lines); 00c1e5a0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines).
- apply_table --dry: {'delete': 24, 'add': 12}; {'delete': 24, 'add': 12} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=3 group_objs=28 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 2 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (15, `DROPPED.tsv`)
- 0x00C164B0 (respell/00c164b0): PK: 1 gained copies not EQ and reachable
- 0x00C54EA0 (respell/00c54ea0): NAME: NO_DESCRIPTIVE at 0143bc2c: ?g_pSal@@3PAVCSalPlatform@@A
- 0x00C5C800 (respell/00c5c800): NAME: NO_DESCRIPTIVE at 0143bc2c: ?g_pSal@@3PAVCSalPlatform@@A
- 0x00C5C880 (respell/00c5c880): NAME: NO_DESCRIPTIVE at 0143bc2c: ?g_pSal@@3PAVCSalPlatform@@A
- 0x00C60410 (respell/00c60410): NAME: NO_DESCRIPTIVE at 00c60410: ?DeleteChangesList@CEAXListener@@QAEXXZ
- 0x00C60930 (respell/00c60930): NAME: NO_DESCRIPTIVE at 00c60410: ?DeleteChangesList@CEAXListener@@QAEXXZ
- 0x00C645D0 (respell/00c645d0): NAME: NO_DESCRIPTIVE at 00c645d0: ?SetEAX4ContextDistanceFactor@CEAXListener@@AAEHM@Z
- 0x00C64630 (respell/00c64630): NAME: NO_DESCRIPTIVE at 00c64630: ?SetEAX4ContextAirAbsorptionHF@CEAXListener@@AAEHM@Z
- 0x00C646E0 (respell/00c646e0): NAME: NO_DESCRIPTIVE at 00c646e0: ?SetEAX4ContextHFReference@CEAXListener@@AAEHM@Z
- 0x00C67F60 (respell/00c67f60): NAME: NO_DESCRIPTIVE at 00c67f60: ?CommitEAX3@CEAXListener@@AAEHXZ
- 0x00C683C0 (respell/00c683c0): NAME: NO_DESCRIPTIVE at 00c683c0: ?EAX4Context@CEAXListener@@QAEHKPAXKPAPAU_CHANGES@@@Z
- 0x00C6AA10 (respell/00c6aa10): NAME: NO_DESCRIPTIVE at 00c6aa10: ?mmxMixUnaligned@@YAXPBFIPAHG@Z
- 0x00C6AC60 (respell/00c6ac60): NAME: NO_DESCRIPTIVE_MARK at 00c6ac60: ?MixSourceMono@CSalBaseReverb@@QAEXPBFG@Z
- 0x00C6AC90 (respell/00c6ac90): NAME: NO_DESCRIPTIVE_MARK at 00c6ac90: ?MixSourceMonoFade@CSalBaseReverb@@QAEXPBFGF@Z
- 0x00C6ACC0 (respell/00c6acc0): NAME: NO_DESCRIPTIVE at 00c6aa10: ?mmxMixUnaligned@@YAXPBFIPAHG@Z

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / remove); `CATALOG.tsv`.
