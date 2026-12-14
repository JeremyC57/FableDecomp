# g13: 4 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 4 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 4 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 7 rename lines over 6 addresses; 4 rows change their own symbol (`SELF_SYMBOLS.tsv` 4 lines, `RELABEL.tsv` 4, `LABELS.tsv` 4).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 4 lines; `DESCRIPTIVE.tsv` 4 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 1 status moves, none to a worse status, no new split, no address gains a spelling:
  - - -> agree_std: 1
- 0 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (4 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 4 RELOCATION_MATCH; every test PASS.
- HEAD baseline: 4 RELOCATION_MATCH.
- objcmp HEAD object v new object: 4 of 4 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 0 EQ, 0 NOADDR, 0 NEQ (HEAD objects: 0 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 3 rows: 00c271d0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00c29eb0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00c29f50 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines).
- apply_table --dry: {'add': 1}; {'add': 1} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=0 group_objs=4 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 0 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (21, `DROPPED.tsv`)
- 0x00C22920 (respell/00c22920): PK: 1 gained copies not EQ and reachable
- 0x00C22A40 (respell/00c22a40): PK: 1 gained copies not EQ and reachable
- 0x00C22B40 (respell/00c22b40): PK: 1 gained copies not EQ and reachable
- 0x00C23370 (respell/00c23370): PK: 1 gained copies not EQ and reachable
- 0x00C23420 (respell/00c23420): PK: 1 gained copies not EQ and reachable
- 0x00C23C10 (respell/00c23c10): PK: 1 gained copies not EQ and reachable
- 0x00C23E00 (respell/00c23e00): PK: 1 gained copies not EQ and reachable
- 0x00C24050 (respell/00c24050): PK: 1 gained copies not EQ and reachable
- 0x00C287E0 (respell/00c287e0): PK: 1 gained copies not EQ and reachable
- 0x00C44EB0 (respell/00c44eb0): PK: 2 gained copies not EQ and reachable
- 0x00C454E0 (respell/00c454e0): PK: 1 gained copies not EQ and reachable
- 0x00C45590 (respell/00c45590): PK: 1 gained copies not EQ and reachable
- 0x00C09380 (respell/00c09380): NAME: NO_DESCRIPTIVE at 00c10320: ??1CLockPair_00c10100@@QAE@XZ
- 0x00C094A0 (respell/00c094a0): NAME: NO_DESCRIPTIVE at 00c0a6d0: ??0CLockPair_00c10100@@QAE@XZ
- 0x00C097F0 (respell/00c097f0): TRACKER: MORE_SPELLINGS 00c16580 split_unknown 2 -> 3 ??1CHelper_00c09380@@QAE@XZ (00c09380) || ??1CVtable012b2ab0@@QAE@XZ (00c097f0) || ?ClearAllChildPrimitives@CEnginePrimitiveRenderer@@QAEXXZ (self)
- 0x00C27E60 (respell/00c27e60): TRACKER: MORE_SPELLINGS 00c27e60 split_unknown 2 -> 3 ?Cleanup@CStackOwner_00c287e0@@QAEXXZ (00c287e0) || ?ReleaseBuffer@CHandleBasedMemoryPool_Methods@@QAEXXZ (00c28240) || ?ReleaseBuffer@PKCHandleBasedMemoryPool@@QAEXX
- 0x00C22520 (respell/00c22520): TRACKER: NEW_SPLIT 00c287e0 standin -> split_unknown ??1CStackOwner_00c287e0@@QAE@XZ (self) || ??1PKCHandleBasedMemoryPool@@QAE@XZ (00c22520)
- 0x00C44F80 (respell/00c44f80): TRACKER: MORE_SPELLINGS 00c22a00 split_unknown 2 -> 3 ??1?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QAE@XZ (00c44f80) || ??1CBankArray@@QAE@XZ (00c22520) || ?ChangeScene@@YIXPAVCGraphicDataBank@@@Z (self)
- 0x00C23BA0 (respell/00c23ba0): TRACKER: NEW_SPLIT 00c23ba0 standin -> split_unknown ??1?$PKCFrallocStatic@VCSoundEvent@@@@QAE@XZ (self) || ??1CVtable_012b3a94@@QAE@XZ (00c22520)
- 0x00C23FE0 (respell/00c23fe0): TRACKER: NEW_SPLIT 00c23fe0 standin -> split_unknown ??1?$PKCFrallocStatic@UCCodaPlayback@@@@QAE@XZ (self) || ??1CVtable_012b3a9c@@QAE@XZ (00c22520)
- 0x00C24240 (respell/00c24240): TRACKER: NEW_SPLIT 00c24240 standin -> split_unknown ??1?$PKCFrallocStatic@VCSoundEventGroup@@@@QAE@XZ (self) || ??1CVtable_012b3aa4@@QAE@XZ (00c22520)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
