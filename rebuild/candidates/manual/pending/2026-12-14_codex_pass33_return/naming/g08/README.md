# g08: 98 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 98 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 93 landed, 5 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 98 rows come from units a selection table or note of the return cites; **0 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 225 rename lines over 112 addresses; 69 rows change their own symbol (`SELF_SYMBOLS.tsv` 76 lines, `RELABEL.tsv` 43, `LABELS.tsv` 68).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 1 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 31 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 64 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_fixable -> agree_pdb: 17
  - split_unknown -> agree_std: 16
  - rtti_identified -> agree_pdb: 10
  - split_unknown -> agree_pdb: 7
  - split_unknown -> split_fixable: 4
  - agree_unverified -> agree_pdb: 4
  - standin -> agree_pdb: 3
  - standin -> agree_std: 1
  - agree_unverified -> agree_std: 1
  - agree_std -> agree_pdb: 1
- 26 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (98 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 94 RELOCATION_MATCH, 4 MATCH; every test PASS.
- HEAD baseline: 94 RELOCATION_MATCH, 4 MATCH.
- objcmp HEAD object v new object: 98 of 98 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 188 EQ, 696 NOADDR, 0 NEQ (HEAD objects: 13 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 30 rows: 004ba4e0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 004db2e7 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (9 BAD lines); 005c3947 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines); 0064cc65 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (3 BAD lines); 0064d2c5 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (1 BAD lines); 0064dab4 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (3 BAD lines); 00652f0a new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (5 BAD lines); 00657d60 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (3 BAD lines); 006a34a0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 006a3520 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 006a38c0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 006a3bf0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines).
- apply_table --dry: {'delete': 93, 'rewitness': 31, 'add': 32}; {'delete': 93, 'rewitness': 31, 'add': 32} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=37 group_objs=98 new: rc=145 LNK2005/LNK1169 lines=2 | head: rc=145 LNK2005/LNK1169 lines=3 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 22 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (35, `DROPPED.tsv`)
- 0x00693B30 (respell/00693b30): PK: 2 gained copies not EQ and reachable
- 0x006A3130 (respell/006a3130): PK: 4 gained copies not EQ and reachable
- 0x006A3180 (respell/006a3180): PK: 4 gained copies not EQ and reachable
- 0x006A31D0 (respell/006a31d0): PK: 4 gained copies not EQ and reachable
- 0x006A3220 (respell/006a3220): PK: 4 gained copies not EQ and reachable
- 0x006A3300 (respell/006a3300): PK: 4 gained copies not EQ and reachable
- 0x006AC910 (respell/006ac910): PK: 1 NEQ copies (HEAD 0)
- 0x006E11F0 (respell/006e11f0): PK: 1 gained copies not EQ and reachable
- 0x006E4BD0 (respell/006e4bd0): PK: 4 gained copies not EQ and reachable
- 0x0082C5E0 (respell/0082c5e0): PK: 10 gained copies not EQ and reachable
- 0x009E6FA0 (respell/009e6fa0): PK: 2 gained copies not EQ and reachable
- 0x009E7590 (respell/009e7590): PK: 2 gained copies not EQ and reachable
- 0x00438570 (rows/00651273/respell/00438570): NAME: NO_DESCRIPTIVE at 013b878c: ?PGuiDef@CPlayerGui@@2V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A
- 0x004B1590 (respell/004b1590): TRACKER: MORE_SPELLINGS 004b8c50 split_unknown 4 -> 5 ?clear@?$CSTLList@UCObjective@@@@QAEXXZ (004b4770) || ?clear@?$_List_base@VCObjective@CQuestManager@@V?$allocator@VCObjective@CQuestManager@@@std@@@std@@QAEXXZ (004b1
- 0x004DF7FF (respell/004df7ff): TRACKER: NEW_SPLIT 004dd12f standin -> split_unknown ??0?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@J@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@U?$less@W4EClothingSuitPart@ (004df
- 0x004E76DF (respell/004e76df): TRACKER: NEW_SPLIT 004dd170 standin -> split_unknown ??0?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVC (004e7
- 0x00656FAB (respell/00656fab): TRACKER: NEW_SPLIT 00515c20 standin -> split_unknown ?erase@?$vector@VC2DCoordI@@V?$allocator@VC2DCoordI@@@std@@@std@@QAEPAVC2DCoordI@@PAV3@0@Z (00656fab) || ?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z (self)
- 0x00651A7E (respell/00651a7e): TRACKER: NEW_SPLIT 00651a7e agree_unverified -> split_fixable ??0CDrawAbilityButtons@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z (self) || ??0C
- 0x0071C7C0 (respell/0071c7c0): TRACKER: NEW_SPLIT 0071c7c0 agree_unverified -> split_fixable ?AddParticles@CTCHeroMorph@@AAEXW4EHeroMorphType@@M@Z (self) || ?AddParticles@CTCHeroMorph@@QAEXJM@Z (0071de80)
- 0x004D545A (respell/004d545a): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (9 BAD lines) / head: GATE2 BAD (1 BAD lines))
- 0x004D54B2 (respell/004d54b2): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (9 BAD lines) / head: GATE2 BAD (1 BAD lines))
- 0x004DB15E (respell/004db15e): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (8 BAD lines) / head: GATE2 BAD (3 BAD lines))
- 0x004DC991 (respell/004dc991): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (10 BAD lines) / head: GATE2 BAD (5 BAD lines))
- 0x004DCA3A (respell/004dca3a): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (10 BAD lines) / head: GATE2 BAD (1 BAD lines))
- 0x004E0900 (respell/004e0900): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (4 BAD lines) / head: GATE2 BAD (3 BAD lines))
- 0x004E7CC3 (respell/004e7cc3): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines))
- 0x0065EF94 (respell/0065ef94): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (4 BAD lines) / head: GATE2 BAD (3 BAD lines))
- 0x007BCF67 (respell/007bcf67): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (10 BAD lines) / head: GATE2 BAD (1 BAD lines))
- 0x007BF460 (respell/007bf460): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (11 BAD lines) / head: GATE2 BAD (7 BAD lines))
- 0x008ED650 (respell/008ed650): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines))
- 0x007F1930 (respell/007f1930): LINK: LNK2005 ??$GetSubDef@VCRumbleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCRumbleDef@@@@@Z defined in 007f1ee0.obj and 007f1930.obj (HEAD link has no such duplicate)
- 0x00807B70 (respell/00807b70): LINK: LNK2005 ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ defined in 00a01b50.obj and 00807b70.obj (HEAD link has no such duplicate)
- 0x00659C7E (respell/00659c7e): TRACKER: NEW_SPLIT 0065ef94 agree_unverified -> split_fixable ??0CVillageTaskCarryCrate@@QAE@AAVCThing@@_NJ@Z (00659c7e) || ??0CVillageTaskCarryCrate@@QAE@PAVCThing@@_NJ@Z (self)
- 0x007F1B70 (respell/007f1b70): LINK: LNK2005 ??$GetSubDef@VCRumbleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCRumbleDef@@@@@Z defined in 007f1ee0.obj and 007f1b70.obj (HEAD link has no such duplicate)
- 0x00809D60 (respell/00809d60): LINK: LNK2005 ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ defined in 00a01b50.obj and 00809d60.obj (HEAD link has no such duplicate)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
