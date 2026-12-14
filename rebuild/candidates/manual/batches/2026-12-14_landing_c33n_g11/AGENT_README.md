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

## Descriptive names replaced by other descriptive names (`DESCRIPTIVE.tsv` replace lines)

One address, one registry line: each of these addresses already has a best-guess name in `descriptive_names.tsv`; the group replaces it.
Per line: the registry spelling, the new spelling with Codex's basis and note, the class tokens that change, and where the old class is
still named after this group (table / self lines the group does not touch, landed sources outside the group).

- **0x00C1EA20**: `?IsUnreferenced@CScriptOwnerThing@@QBE_NXZ` -> `?IsUnreferenced@CSample@@QBE_NXZ` (style). 00C0EC90 supplies a sample from the host array. 00C1EAA0 constructs it with the word at +0x1E zero. 00C1EA30 and 00C1EA40 increment and decrement that word. This function checks it for zero. Private libpk name, descriptive. See respell/00c0ec10/PROOF.md. (Codex pass 33 DESCRIPTIVE.tsv)
  - old class `CScriptOwnerThing` (new: `CSample`): after the group 0 table lines, 0 self lines and 0 landed sources outside the group still name it (none: the class name moves as a whole)

## Class rename CScriptOwnerThing -> CSample (descriptive to descriptive, 0x00C1EA20 and its users)
- `descriptive_names.tsv` holds `?IsUnreferenced@CScriptOwnerThing@@QBE_NXZ` for 0x00C1EA20 (style, "libpk light descriptive name"); the
  group **replaces** it with `?IsUnreferenced@CSample@@QBE_NXZ` (style). libpk is private: no PDB, FSE, string or GameCODA record names the class,
  so both are best-evidence names and the question is which is the more accurate one.
- Evidence for a sound sample, not a script owner: 0x00C0EC90 walks the host's array of these objects and destroys the unreferenced ones;
  0x00C1EAA0 constructs one with the word at +0x1E zero; 0x00C1EA30 / 0x00C1EA40 increment / decrement that word and 0x00C1EA20 tests it for
  zero (a use count); 0x00C0E870 allocates the 28-byte driver that receives the object's pointer together with the 20-byte
  `CSoundPlayParameters` and links itself into the object's host list; the catalog already calls 0x00C1EA40 `CSoundSample::Release`.
  Nothing in these bodies touches a script or a thing. (Codex: `respell/00c0ec10/PROOF.md`, DESCRIPTIVE.tsv 00c1ea20.)
- Consistency: the only landed rows whose text names `CScriptOwnerThing` are 0x00C1EA20 (self), 0x00C0EC10 `CScriptHost::DestroyOwner`
  (self: the parameter type), 0x00C0EC90 (binds both) and 0x00C0EAF0 (a declaration). All four are in this group and move together; the
  table and self_symbols hold no other `CScriptOwnerThing` spelling after it (`grep` over reloc_bindings / self_symbols: the three lines
  this group changes). Their kept landed comments are respelt (`CScriptOwnerThing` -> `CSample`).
- Still open, not changed here: the catalog names of the neighbours 0x00C1EA30 (`CParticle::IncrementLifetimer`) and 0x00C1EAA0
  (`CUIComponentBase::CUIComponentBase`) are older stand-in labels for the same class.

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
