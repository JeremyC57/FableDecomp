# g06: 35 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 35 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 35 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 68 rename lines over 41 addresses; 24 rows change their own symbol (`SELF_SYMBOLS.tsv` 31 lines, `RELABEL.tsv` 16, `LABELS.tsv` 24).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 1 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 5 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 30 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_fixable -> agree_pdb: 12
  - agree_unverified -> agree_pdb: 9
  - rtti_identified -> agree_pdb: 2
  - split_unknown -> agree_pdb: 2
  - standin -> agree_descriptive: 1
  - standin -> agree_pdb: 1
  - split_unknown -> split_fixable: 1
  - - -> agree_pdb: 1
  - agree_std -> agree_pdb: 1
- 6 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (35 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 28 RELOCATION_MATCH, 7 MATCH; every test PASS.
- HEAD baseline: 28 RELOCATION_MATCH, 7 MATCH.
- objcmp HEAD object v new object: 35 of 35 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 56 EQ, 157 NOADDR, 0 NEQ (HEAD objects: 8 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 7 rows: 00cdf430 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00da7d30 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (74 BAD lines); 00e6aac0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00e9dac0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00eb6200 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (4 BAD lines); 00eed6b0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00f083a0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines).
- apply_table --dry: {'delete': 28, 'rewitness': 5, 'add': 9}; {'delete': 28, 'rewitness': 5, 'add': 9} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=11 group_objs=35 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 2 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (8, `DROPPED.tsv`)
- 0x00B91460 (respell/00b91460): PACKAGE_RELATIVE_INCLUDE: the unit includes ../00b90270/00b90270.cpp (a sibling unit by package path); the compile never finishes outside the package layout
- 0x00D167C0 (respell/00d167c0): PK: 2 gained copies not EQ and reachable
- 0x00D169E0 (respell/00d169e0): PK: 2 gained copies not EQ and reachable
- 0x00D16DC0 (respell/00d16dc0): PK: 2 gained copies not EQ and reachable
- 0x00D9D4F0 (respell/00d9d4f0): PK: 2 gained copies not EQ and reachable
- 0x00E1F3E0 (respell/00e1f3e0): PK: 2 gained copies not EQ and reachable
- 0x00E38F80 (respell/00e38f80): PK: 2 gained copies not EQ and reachable
- 0x00F08A30 (respell/00f08a30): PK: 2 gained copies not EQ and reachable

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
