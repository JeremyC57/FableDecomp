# g30: 23 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 15 leaf-only, 8 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 23 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 3 rows come from units a selection table or note of the return cites; **20 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 10 rename lines over 10 addresses; 6 rows change their own symbol (`SELF_SYMBOLS.tsv` 15 lines, `RELABEL.tsv` 6, `LABELS.tsv` 6).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 0 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 7 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_std: 4
  - split_fixable -> agree_pdb: 1
  - standin -> agree_std: 1
  - agree_unverified -> agree_std: 1
- 1 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (9 rows) or HEAD's own header verdict (14 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 22 RELOCATION_MATCH, 1 MATCH; every test PASS.
- HEAD baseline: 22 RELOCATION_MATCH, 1 MATCH.
- objcmp HEAD object v new object: 23 of 23 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 35 EQ, 212 NOADDR, 18 NEQ (HEAD objects: 21 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 4 rows: 00a127d0 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines); 00a36e70 new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines); 00a3acc0 new: GATE2 BAD (2 BAD lines) / head: GATE2 BAD (2 BAD lines); 00c27af0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines).
- apply_table --dry: {'delete': 2}; {'delete': 2} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=3 group_objs=23 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 6 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (17, `DROPPED.tsv`)
- 0x00A2E970 (rows/00509a20/respell/00a2e970): TEST: LINK_FAIL with the landed test and with the Codex test
- 0x00C25CA0 (respell/00c25ca0): NO_RENAME_LEFT: on current HEAD the unit changes no symbol of the object; replacing the body would be a text port with no naming effect
- 0x00C262A0 (respell/00c262a0): NO_RENAME_LEFT: on current HEAD the unit changes no symbol of the object; replacing the body would be a text port with no naming effect
- 0x00C275E0 (respell/00c275e0): NO_RENAME_LEFT: on current HEAD the unit changes no symbol of the object; replacing the body would be a text port with no naming effect
- 0x00C27670 (respell/00c27670): NO_RENAME_LEFT: on current HEAD the unit changes no symbol of the object; replacing the body would be a text port with no naming effect
- 0x00C279A0 (respell/00c279a0): NO_RENAME_LEFT: on current HEAD the unit changes no symbol of the object; replacing the body would be a text port with no naming effect
- 0x00C279E0 (respell/00c279e0): NO_RENAME_LEFT: on current HEAD the unit changes no symbol of the object; replacing the body would be a text port with no naming effect
- 0x00C27A20 (respell/00c27a20): NO_RENAME_LEFT: on current HEAD the unit changes no symbol of the object; replacing the body would be a text port with no naming effect
- 0x00A10800 (respell/00a10800): NAME: NO_DESCRIPTIVE at 00a102b0: ?WordWrap_CanBreakLineAt@@YI_NPBG0@Z
- 0x00C165A0 (respell/00c165a0): NAME: NO_DESCRIPTIVE at 00c0edf0: ??0CScriptHost@@QAE@PAX@Z
- 0x00C20370 (respell/00c20370): NAME: NO_DESCRIPTIVE at 00c256f0: ??8C3DVector@@QBIHABV0@@Z
- 0x00C12CD0 (respell/00c12cd0): TRACKER: NEW_SPLIT 00c12940 agree_unverified -> split_unknown ?StartEvent@CSoundEventManager@@QAEPAUCSoundEvent@@JPBUCSoundPlayParameters@@JPAUCDriver@@PBUCPKVoiceParams@@PAJ@Z (self) || ?StartEvent@CSoundEventManager@@Q
- 0x00C21F20 (respell/00c21f20): TRACKER: NEW_SPLIT 00c21f20 standin -> split_unknown ?Allocate@CSoundGroupPool_00c21f20@@QAEPAVCSoundGroup_00c29ec0@@XZ (00c131c0) || ?AllocateGroup@CSoundEventSet@@QAEPAVCSoundEventGroup@@XZ (self)
- 0x00C26410 (respell/00c26410): TRACKER: NEW_SPLIT 00c26410 agree_unverified -> split_unknown ?AddUsers@CStreamBuffer@@QAEXPAUCPanel@@J@Z (00c20950) || ?AddUsers@CStreamBuffer@@QAEXPAUCSoundEventManager@@J@Z (self)
- 0x00C26480 (respell/00c26480): TRACKER: NEW_SPLIT 00c26480 agree_unverified -> split_unknown ?RemoveUsers@CStreamBuffer@@QAEXPAUCPanel@@J@Z (00c209c0) || ?RemoveUsers@CStreamBuffer@@QAEXPAUCSoundEventManager@@J@Z (self)
- 0x00C27E60 (respell/00c27e60): TRACKER: MORE_SPELLINGS 00c27e60 split_unknown 2 -> 3 ?Cleanup@CStackOwner_00c287e0@@QAEXXZ (00c287e0) || ?ReleaseBuffer@CHandleBasedMemoryPool_Methods@@QAEXXZ (00c28240) || ?ReleaseBuffer@PKCHandleBasedMemoryPool@@QAEXX
- 0x009E99C0 (respell/009e99c0): VFTABLE: vtgate2 has BAD lines HEAD lacks (new: GATE2 BAD (3 BAD lines) / head: GATE2 BAD (3 BAD lines))

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
