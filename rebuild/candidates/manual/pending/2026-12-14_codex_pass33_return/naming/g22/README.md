# g22: 26 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 26 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 26 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 0 rows come from units a selection table or note of the return cites; **26 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 44 rename lines over 44 addresses; 25 rows change their own symbol (`SELF_SYMBOLS.tsv` 25 lines, `RELABEL.tsv` 14, `LABELS.tsv` 25).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 1 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 1 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 35 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_fixable -> agree_pdb: 14
  - rtti_conflict -> agree_pdb: 8
  - agree_unverified -> agree_pdb: 4
  - standin -> agree_pdb: 3
  - split_unknown -> split_fixable: 2
  - rtti_identified -> agree_pdb: 1
  - agree_descriptive -> agree_pdb: 1
  - agree_std -> agree_pdb: 1
  - - -> agree_pdb: 1
- 5 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (26 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 21 RELOCATION_MATCH, 5 MATCH; every test PASS.
- HEAD baseline: 21 RELOCATION_MATCH, 5 MATCH.
- objcmp HEAD object v new object: 26 of 26 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 33 EQ, 111 NOADDR, 1 NEQ (HEAD objects: 2 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 14 rows: 004047d0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00447a20 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (2 BAD lines); 00447ad0 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (2 BAD lines); 00447af0 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (2 BAD lines); 00447b10 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (2 BAD lines); 00447b30 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (2 BAD lines); 00447b50 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (2 BAD lines); 00447b70 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (2 BAD lines); 00447b90 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (2 BAD lines); 00996230 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (2 BAD lines); 00bf3380 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (1 BAD lines); 00df99f0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines).
- apply_table --dry: {'delete': 14, 'rewitness': 1, 'add': 8}; {'delete': 14, 'rewitness': 1, 'add': 8} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=11 group_objs=26 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=145 LNK2005/LNK1169 lines=8 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 2 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (14, `DROPPED.tsv`)
- 0x0043F450 (rows/005b9641/respell/0043f450): PK: 2 gained copies not EQ and reachable
- 0x004C2130 (rows/005b9641/respell/004c2130): PK: 2 gained copies not EQ and reachable
- 0x004C3CD0 (rows/0070e2a0/respell/004c3cd0): PK: 2 gained copies not EQ and reachable
- 0x00A87120 (respell/00a87120): PK: 1 NEQ copies (HEAD 0)
- 0x00A87140 (respell/00a87140): PK: 1 NEQ copies (HEAD 0)
- 0x00D16BB0 (respell/00d16bb0): PK: 2 gained copies not EQ and reachable
- 0x00F08C30 (respell/00f08c30): PK: 2 gained copies not EQ and reachable
- 0x00F09640 (respell/00f09640): PK: 2 gained copies not EQ and reachable
- 0x00989BF0 (respell/00989bf0): NAME: NO_DESCRIPTIVE at 013bc3b0: ?ps_constants@?4??UpdatePixelShaderConstants@CShaderRenderManager@@AAEXXZ@4PAVC4DVector@@A
- 0x006FEE20 (rows/00677970/respell/006fee20): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (4 BAD lines) / head: GATE2 BAD (1 BAD lines))
- 0x006FF9A0 (rows/00677970/respell/006ff9a0): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (5 BAD lines) / head: GATE2 BAD (1 BAD lines))
- 0x005BC988 (rows/005a94bd/respell/005bc988): MULTI_TARGET: ?GetHighlightedItem@CCategory@NInventory@@QBEJXZ would be bound at two addresses
- 0x005BCAE3 (rows/005a94bd/respell/005bcae3): MULTI_TARGET: ?GetHighlightedItem@CCategory@NInventory@@QBEJXZ would be bound at two addresses
- 0x007868A0 (respell/007868a0): LINK: LNK2005 ??$GetSubDef@VCSkeletalMorphDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCSkeletalMorphDef@@@@@Z defined in 00787060.obj and 007868a0.obj (HEAD link has no such duplicate)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
