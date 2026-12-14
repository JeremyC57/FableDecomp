# g02: 31 landed rows respelt in place from Codex pass 33 units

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
- Tests: 31 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 83 rename lines over 69 addresses; 29 rows change their own symbol (`SELF_SYMBOLS.tsv` 29 lines, `RELABEL.tsv` 14, `LABELS.tsv` 29).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 1 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 13 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 50 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_fixable -> agree_pdb: 20
  - split_unknown -> split_fixable: 9
  - agree_unverified -> agree_pdb: 5
  - standin -> agree_pdb: 4
  - split_unknown -> agree_pdb: 4
  - rtti_identified -> agree_pdb: 3
  - agree_descriptive -> agree_pdb: 3
  - split_unknown -> agree_std: 1
  - agree_std -> agree_pdb: 1
- 9 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (31 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 29 RELOCATION_MATCH, 2 MATCH; every test PASS.
- HEAD baseline: 29 RELOCATION_MATCH, 2 MATCH.
- objcmp HEAD object v new object: 31 of 31 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 52 EQ, 285 NOADDR, 0 NEQ (HEAD objects: 12 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 2 rows: 00bc7a50 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (3 BAD lines); 00f274d0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (3 BAD lines).
- apply_table --dry: {'rewitness': 13, 'delete': 39, 'add': 21}; {'rewitness': 13, 'delete': 39, 'add': 21} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=36 group_objs=31 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 4 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (10, `DROPPED.tsv`)
- 0x00447A40 (rows/00446ef0/respell/00447a40): PK: 9 gained copies not EQ and reachable
- 0x00502170 (respell/00502170): PK: 3 gained copies not EQ and reachable
- 0x0078971D (rows/0078891d/respell/0078971d): PK: 3 NEQ copies (HEAD 2)
- 0x00A24A80 (rows/00509a20/respell/00a24a80): PK: 35 gained copies not EQ and reachable
- 0x00B90270 (respell/00b90270): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (8 BAD lines) / head: GATE2 BAD (9 BAD lines))
- 0x00AF08D0 (rows/004a1cb0/respell/00af08d0): LINK: LNK2005 ??0CEnginePrimitiveParticleGroup@@QAE@MABVC3DBoundingSphere@@_N1W4EEngineEffectWaterStage@@111@Z defined in 00af08d0.obj and 00aee560.obj (HEAD link has no such duplicate)
- 0x00AF3FB0 (rows/004a1cb0/respell/00af3fb0): LINK: LNK2005 ?GetBoundingSphereWorldSpace@CParticleSystem@NParticleEngine@@QAE_NAAVC3DBoundingSphere@@MABV?$CParticleUpdateParameters@KK@2@@Z defined in 00af3fb0.obj and 00aed2f0.obj (HEAD link has no such duplicate)
- 0x00AED2F0 (rows/004a1cb0/respell/00aed2f0): LINK: LNK2005 ?GetCurrentPos@CParticleEmitter@NParticleEngine@@QBE?AVC3DVector@@XZ defined in 00aed2f0.obj and 006e1b10.obj (HEAD link has no such duplicate)
- 0x00AEB2D0 (rows/004a1cb0/respell/00aeb2d0): LINK: LNK2005 ?Insert@CParticleEmitterList@NParticleEngine@@AAE_NAAV?$list@V?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@ABV?$CCo
- 0x00AF40B0 (rows/004a1cb0/respell/00af40b0): LINK: LNK2005 ?PreparePrimitives@CParticleSystem@NParticleEngine@@QAEXMABVCEnginePrimitivePrepareInfo@@AAVCEnginePrimitiveHandle@@@Z defined in 00af40b0.obj and 00aee560.obj (HEAD link has no such duplicate)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / remove); `CATALOG.tsv`.
