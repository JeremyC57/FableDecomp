# g26: 18 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 18 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 18 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 8 rows come from units a selection table or note of the return cites; **10 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 28 rename lines over 12 addresses; 6 rows change their own symbol (`SELF_SYMBOLS.tsv` 10 lines, `RELABEL.tsv` 5, `LABELS.tsv` 6).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 16 lines; `DESCRIPTIVE.tsv` 7 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 3 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 6 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_descriptive: 3
  - split_fixable -> agree_pdb: 2
  - agree_unverified -> agree_descriptive: 1
- 2 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (18 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 18 RELOCATION_MATCH; every test PASS.
- HEAD baseline: 18 RELOCATION_MATCH.
- objcmp HEAD object v new object: 18 of 18 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 25 EQ, 40 NOADDR, 0 NEQ (HEAD objects: 3 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 4 rows: 0099abf0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00a5afb0 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00a5b190 new: GATE2 OK (0 BAD lines) / head: GATE2 OK (0 BAD lines); 00c60930 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines).
- apply_table --dry: {'rewitness': 3, 'delete': 9, 'add': 5}; {'rewitness': 3, 'delete': 9, 'add': 5} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=2 group_objs=18 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 2 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (22, `DROPPED.tsv`)
- 0x00404720 (rows/00509a20/respell/00404720): PK: 1 gained copies not EQ and reachable
- 0x00C09380 (respell/00c09380): NAME: NO_DESCRIPTIVE at 00c10320: ??1CLockPair_00c10100@@QAE@XZ
- 0x00C094A0 (respell/00c094a0): NAME: NO_DESCRIPTIVE at 00c0a6d0: ??0CLockPair_00c10100@@QAE@XZ
- 0x00C1BB80 (respell/00c1bb80): NAME: NO_DESCRIPTIVE at 00c1ba20: ?EncodeFixed16@@YGJM@Z
- 0x00C1BBA0 (respell/00c1bba0): NAME: NO_DESCRIPTIVE at 00c1ba20: ?EncodeFixed16@@YGJM@Z
- 0x00C22520 (respell/00c22520): NAME: NEW_IS_STANDIN at 012b3860: ??_7CVtable_012b3860@@6B@
- 0x00C2E2B0 (respell/00c2e2b0): NAME: NO_DESCRIPTIVE at 00c0e870: ?CreateDriver@CScriptHost@@QAEPAUCDriver@@PAUCSample@@ABUCSoundPlayParameters@@@Z
- 0x00C44AB0 (respell/00c44ab0): NAME: NO_DESCRIPTIVE at 00c0b420: ?GetGain@CAudioParamBlock@@QBEMMG@Z
- 0x00C44F80 (respell/00c44f80): NAME: NEW_IS_STANDIN at 012b7ca0: ??_7CVtable_012b7ca0@@6B@
- 0x00C683C0 (respell/00c683c0): TRACKER: NEW_SPLIT 00c64420 agree_unverified -> split_unknown ?SetEAX4ContextPrimaryFXSlotID@CEAXListener@@AAEHU_GUID@@@Z (00c683c0) || ?SetPrimaryFXSlotID@CEAXListener@@QAEJU_GUID@@@Z (00c67ae0)
- 0x00C645D0 (respell/00c645d0): TRACKER: NEW_SPLIT 00c645d0 agree_unverified -> split_unknown ?SetDistanceFactor@CEAXListener@@QAEJM@Z (00c67ae0) || ?SetEAX4ContextDistanceFactor@CEAXListener@@AAEHM@Z (00c683c0,self)
- 0x00C64630 (respell/00c64630): TRACKER: NEW_SPLIT 00c64630 agree_unverified -> split_unknown ?SetAirAbsorptionHF@CEAXListener@@QAEJM@Z (00c67ae0) || ?SetEAX4ContextAirAbsorptionHF@CEAXListener@@AAEHM@Z (00c683c0,self)
- 0x00C646E0 (respell/00c646e0): TRACKER: NEW_SPLIT 00c646e0 agree_unverified -> split_unknown ?SetEAX4ContextHFReference@CEAXListener@@AAEHM@Z (00c683c0,self) || ?SetHFReference@CEAXListener@@QAEJM@Z (00c67ae0)
- 0x00C67F60 (respell/00c67f60): TRACKER: NEW_SPLIT 00c67f60 agree_unverified -> split_unknown ?CommitDeferredSettings@CEAXListener@@QAEJXZ (00c68f90) || ?CommitEAX3@CEAXListener@@AAEHXZ (00c683c0,self)
- 0x00C6AC90 (respell/00c6ac90): TRACKER: NEW_SPLIT 00c6aae0 agree_descriptive -> split_unknown ?ScaleAccumulate16RampMMX@@YAXPBFKPAJFF@Z (self) || ?mmxMixFadeUnaligned@@YAXPBFIPAHGF@Z (00c6ac90)
- 0x00C097F0 (respell/00c097f0): TRACKER: MORE_SPELLINGS 00c16580 split_unknown 2 -> 3 ??1CHelper_00c09380@@QAE@XZ (00c09380) || ??1CVtable012b2ab0@@QAE@XZ (00c097f0) || ?ClearAllChildPrimitives@CEnginePrimitiveRenderer@@QAEXXZ (self)
- 0x00C23BA0 (respell/00c23ba0): TRACKER: NEW_SPLIT 00c23ba0 standin -> split_unknown ??1?$PKCFrallocStatic@VCSoundEvent@@@@QAE@XZ (self) || ??1CVtable_012b3a94@@QAE@XZ (00c22520)
- 0x00C23FE0 (respell/00c23fe0): TRACKER: NEW_SPLIT 00c23fe0 standin -> split_unknown ??1?$PKCFrallocStatic@UCCodaPlayback@@@@QAE@XZ (self) || ??1CVtable_012b3a9c@@QAE@XZ (00c22520)
- 0x00C24240 (respell/00c24240): TRACKER: NEW_SPLIT 00c24240 standin -> split_unknown ??1?$PKCFrallocStatic@VCSoundEventGroup@@@@QAE@XZ (self) || ??1CVtable_012b3aa4@@QAE@XZ (00c22520)
- 0x00C383D0 (respell/00c383d0): TRACKER: MORE_SPELLINGS 00c383d0 split_unknown 2 -> 3 ?Add@CRegistryLayer_00c383d0@@QAEPAUCRegisteredItem@@PAU2@_N1@Z (00c621b0) || ?ApplyTo@CAmbientDef@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z (00c62530,self) || ?GetSnapshot@C
- 0x00C62530 (respell/00c62530): TRACKER: MORE_SPELLINGS 00c383d0 split_unknown 2 -> 3 ?Add@CRegistryLayer_00c383d0@@QAEPAUCRegisteredItem@@PAU2@_N1@Z (00c621b0) || ?ApplyTo@CAmbientDef@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z (00c62530,self) || ?GetSnapshot@C
- 0x00C2C7B0 (respell/00c2c7b0): TRACKER: NEW_SPLIT 00c2c7b0 standin -> split_unknown ?Add@CRegistryLayer_00c2c7b0@@QAEPAUCRegisteredItem@@PAU2@_N1@Z (00c383d0) || ?ApplyTo@CAmbientBankLayer@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z (self)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
