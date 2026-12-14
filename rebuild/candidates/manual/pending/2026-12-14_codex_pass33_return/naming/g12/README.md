# g12: 49 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 49 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 45 landed, 4 codex (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 103 rename lines over 50 addresses; 42 rows change their own symbol (`SELF_SYMBOLS.tsv` 46 lines, `RELABEL.tsv` 39, `LABELS.tsv` 42).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 96 lines; `DESCRIPTIVE.tsv` 46 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 9 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 17 status moves, none to a worse status, no new split, no address gains a spelling:
  - split_unknown -> agree_descriptive: 12
  - split_unknown -> agree_std: 2
  - standin -> agree_descriptive: 1
  - split_unknown -> agree_unverified: 1
  - standin -> agree_std: 1
- 19 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (49 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 40 RELOCATION_MATCH, 9 MATCH; every test PASS.
- HEAD baseline: 40 RELOCATION_MATCH, 9 MATCH.
- objcmp HEAD object v new object: 49 of 49 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 1 EQ, 13 NOADDR, 0 NEQ (HEAD objects: 0 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 5 rows: 00c1e050 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00c1e080 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00c1eaa0 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines); 00c1eb10 new: GATE2 BAD (1 BAD lines) / head: GATE2 OK (0 BAD lines); 00c44d80 new: GATE2 BAD (1 BAD lines) / head: GATE2 BAD (1 BAD lines).
- apply_table --dry: {'delete': 46, 'rewitness': 9, 'add': 24}; {'delete': 46, 'rewitness': 9, 'add': 24} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=4 group_objs=49 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=145 LNK2005/LNK1169 lines=3 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 2 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (21, `DROPPED.tsv`)
- 0x00C0E770 (respell/00c0e770): PK: 1 gained copies not EQ and reachable
- 0x00C12D50 (respell/00c12d50): PK: 1 gained copies not EQ and reachable
- 0x00C131C0 (respell/00c131c0): PK: 1 gained copies not EQ and reachable
- 0x00C13310 (respell/00c13310): PK: 1 gained copies not EQ and reachable
- 0x00C133D0 (respell/00c133d0): PK: 1 gained copies not EQ and reachable
- 0x00C16310 (respell/00c16310): PK: 1 gained copies not EQ and reachable
- 0x00C1E280 (respell/00c1e280): PK: 1 gained copies not EQ and reachable
- 0x00C1E300 (respell/00c1e300): PK: 1 gained copies not EQ and reachable
- 0x00C44DC0 (respell/00c44dc0): PK: 1 gained copies not EQ and reachable
- 0x00C1BB80 (respell/00c1bb80): NAME: NO_DESCRIPTIVE at 00c1ba20: ?EncodeFixed16@@YGJM@Z
- 0x00C1BBA0 (respell/00c1bba0): NAME: NO_DESCRIPTIVE at 00c1ba20: ?EncodeFixed16@@YGJM@Z
- 0x00C2D920 (respell/00c2d920): NAME: NO_DESCRIPTIVE at 00c2d800: ?BytesToSamples@CAudioFormat@@QAEKK@Z
- 0x00C2E2B0 (respell/00c2e2b0): NAME: NO_DESCRIPTIVE at 00c0e870: ?CreateDriver@CScriptHost@@QAEPAUCDriver@@PAUCSample@@ABUCSoundPlayParameters@@@Z
- 0x00C44AB0 (respell/00c44ab0): NAME: NO_DESCRIPTIVE at 00c0b420: ?GetGain@CAudioParamBlock@@QBEMMG@Z
- 0x00C21F20 (respell/00c21f20): TRACKER: NEW_SPLIT 00c21f20 standin -> split_unknown ?Allocate@CSoundGroupPool_00c21f20@@QAEPAVCSoundGroup_00c29ec0@@XZ (00c131c0) || ?AllocateGroup@CSoundEventSet@@QAEPAVCSoundEventGroup@@XZ (self)
- 0x00C1D950 (-): NAME: NO_DESCRIPTIVE at 00c1d810: ?GetCurrentFrame@CStreamedSample@@QAEKXZ
- 0x00C1D820 (respell/00c1d820): TRACKER: NEW_SPLIT 00c1d820 agree_descriptive -> split_unknown ?GetFirstBlock@CStreamedSample@@QAEKXZ (00c1d8c0,self) || ?GetRemainingTimeSeconds@CStreamedSample@@QAEKXZ (00c1d950)
- 0x00C1D8C0 (respell/00c1d8c0): TRACKER: NEW_SPLIT 00c1d820 agree_descriptive -> split_unknown ?GetFirstBlock@CStreamedSample@@QAEKXZ (00c1d8c0,self) || ?GetRemainingTimeSeconds@CStreamedSample@@QAEKXZ (00c1d950)
- 0x00C383D0 (respell/00c383d0): TRACKER: MORE_SPELLINGS 00c383d0 split_unknown 2 -> 3 ?Add@CRegistryLayer_00c383d0@@QAEPAUCRegisteredItem@@PAU2@_N1@Z (00c621b0) || ?ApplyTo@CAmbientDef@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z (00c62530,self) || ?GetSnapshot@C
- 0x00C62530 (respell/00c62530): TRACKER: MORE_SPELLINGS 00c383d0 split_unknown 2 -> 3 ?Add@CRegistryLayer_00c383d0@@QAEPAUCRegisteredItem@@PAU2@_N1@Z (00c621b0) || ?ApplyTo@CAmbientDef@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z (00c62530,self) || ?GetSnapshot@C
- 0x00C2C7B0 (respell/00c2c7b0): TRACKER: NEW_SPLIT 00c2c7b0 standin -> split_unknown ?Add@CRegistryLayer_00c2c7b0@@QAEPAUCRegisteredItem@@PAU2@_N1@Z (00c383d0) || ?ApplyTo@CAmbientBankLayer@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z (self)

## Descriptive names replaced by other descriptive names (`DESCRIPTIVE.tsv` replace lines)

One address, one registry line: each of these addresses already has a best-guess name in `descriptive_names.tsv`; the group replaces it.
Per line: the registry spelling, the new spelling with Codex's basis and note, the class tokens that change, and where the old class is
still named after this group (table / self lines the group does not touch, landed sources outside the group).

- **0x00C1EBF0**: `?Remove@?$CPtrArray@PAUCDisplayElement@@@@QAEXPAUCDisplayElement@@@Z` -> `?Remove@?$CPtrArray@PAUCSample@@@@QAEXPAUCSample@@@Z` (style). 00C1EB10 removes the current sample from the array at host +2C. The original CDisplayElement pointer was a misidentification. The reverse Find, one-position shift and post-count match. Test data includes duplicate entries and removes the last matching one. (Codex pass 33 DESCRIPTIVE.tsv)
  - old class `CDisplayElement` (new: `CSample`): after the group 0 table lines, 0 self lines and 1 landed sources outside the group still name it: 0x00C1EBC0

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
