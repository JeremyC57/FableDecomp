# g23: 35 landed rows respelt in place from Codex pass 33 units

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
- Tests: 32 landed, 3 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 0 rows come from units a selection table or note of the return cites; **35 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 40 rename lines over 40 addresses; 33 rows change their own symbol (`SELF_SYMBOLS.tsv` 34 lines, `RELABEL.tsv` 9, `LABELS.tsv` 33).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 0 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 35 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_fixable -> agree_pdb: 14
  - standin -> agree_pdb: 9
  - rtti_identified -> agree_pdb: 6
  - agree_unverified -> agree_pdb: 6
- 1 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (35 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 24 RELOCATION_MATCH, 11 MATCH; every test PASS.
- HEAD baseline: 24 RELOCATION_MATCH, 11 MATCH.
- objcmp HEAD object v new object: 35 of 35 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 43 EQ, 136 NOADDR, 0 NEQ (HEAD objects: 10 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 6 rows: 004ec0d4 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 005b6a2d new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00642390 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (3 BAD lines); 00654258 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (3 BAD lines); 006c5410 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (1 BAD lines); 006c54c0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines).
- apply_table --dry: {'delete': 4, 'add': 1}; {'delete': 4, 'add': 1} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=7 group_objs=35 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 10 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (5, `DROPPED.tsv`)
- 0x00550820 (rows/0070e2a0/respell/00550820): PK: 33 gained copies not EQ and reachable
- 0x005508B0 (rows/0070e2a0/respell/005508b0): PK: 33 gained copies not EQ and reachable
- 0x005BBFD6 (rows/005b9641/respell/005bbfd6): TRACKER: NEW_SPLIT 005bbf9d agree_std -> split_unknown ?insert@?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U32@ABU?$pair@$$CBJVCEngin (sel
- 0x00656B1B (respell/00656b1b): TRACKER: NEW_SPLIT 0125a444 agree_std -> split_fixable ??_7CQuestInfoElementBar@@6B@ (0064a450) || ??_7CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@6B@ (00656b1b)
- 0x006E0BE0 (rows/007a76f0/respell/006e0be0): LINK: LNK2005 ??$GetSubDef@VCEntitySoundDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCEntitySoundDef@@@@@Z defined in 0065f604.obj and 006e0be0.obj (HEAD link has no such duplicate)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
