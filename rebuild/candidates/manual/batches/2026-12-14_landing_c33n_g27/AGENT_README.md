# g27: 2 landed rows respelt in place from Codex pass 33 units

A closed group: no renamed address of these rows is renamed by a row of another group (grouping = connected components of
"row renames address", measured from the HEAD and new objects). Built by `../tools/rungroup.py`; rules in `../README.md`.

## What is staged (`FILES.tsv`, `FORMS.tsv`)
- Source form: 2 hybrid.
  - **hybrid**: the landed file's comments (its leading block and its full-line inline notes, old leaf names updated from
    `../comment_map` entries of the row, the old `// Leaf:` / `// Flags:` lines dropped), one line saying the body was ported, then the
    Codex unit's text (its `// Leaf:`, `// Flags:`, shared-header includes and body). The landed code is replaced by Codex's body.
  - **leaf-only**: the unit renames nothing in the object, so the landed file is kept and only its `// Leaf:` line becomes the full
    decorated symbol (this is what puts the row's own spelling into self_symbols / the tracker).
  - **minimal**: the landed file with hand rename edits (`EDITS.py`).
- Tests: 2 landed (`landed` = the landed test file untouched, it passes against the new object;
  `codex` = Codex's test under the landed test's leading comment block, taken because the landed test did not link or pass).

## Selection
- 0 rows come from units a selection table or note of the return cites; **2 from uncited units** (`UNCITED.tsv`). An uncited unit is
  applied only on its own evidence (Codex cannot certify them as a set): object SAME and every new spelling in a PDB name set or
  compiler / STL generated; none of them introduces a descriptive name.

## Renames (`RENAMES.tsv`: row, target, self / callee, old, new, PDB sets of each, verdict)
- 2 rename lines over 1 addresses; 0 rows change their own symbol (`SELF_SYMBOLS.tsv` 1 lines, `RELABEL.tsv` 0, `LABELS.tsv` 0).
- New spellings not in any PDB set (E = Ego_r, F = FableWin, D = Ego_d): 0 lines; `DESCRIPTIVE.tsv` 0 lines (Codex's basis and note,
  or a remove where the registry line names the old guess). Addresses whose new spelling is compiler / STL generated need no line.
- Residual binders (`CENSUS.tsv`): 0 old spellings are still bound by landed rows outside Codex's units; their table lines are rewitnessed,
  not deleted, so those addresses stay split (they were split before).

## Tracker dry run (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
- 0 status moves, none to a worse status, no new split, no address gains a spelling:
- 0 addresses keep their status and lose spellings.

## Gates (`GATES.tsv`, one line per row)
- New grade, strict leaf + strict headers (2 rows) or HEAD's own header verdict (0 rows, `HDR_AS_HEAD.txt`: HEAD's text is refused by strict headers too): 2 RELOCATION_MATCH; every test PASS.
- HEAD baseline: 2 RELOCATION_MATCH.
- objcmp HEAD object v new object: 2 of 2 SAME (bytes, relocation offsets and kinds equal; names only).
- pk_all --leaf --merge-anon --fold-eg, new objects in the applied shadow: 10 EQ, 11 NOADDR, 0 NEQ (HEAD objects: 2 NEQ); gained holds 0.
- vftables (vtgate2, rows that emit a `??_7`): 1 rows: 00ee2a80 new: GATE2 OK (0 BAD lines) / head: GATE2 BAD (3 BAD lines).
- apply_table --dry: {}; {} misses 0 multi-target before 20 after 20 new []. **multi-target after: 20**
- Real VC7.1 link: definers=1 group_objs=2 new: rc=0 LNK2005/LNK1169 lines=0 | head: rc=0 LNK2005/LNK1169 lines=0 | new-only dups: 0.

## Catalog (`CATALOG.tsv`)
- 0 lines: a pass pattern changes where Codex's test prints `<addr>_TEST PASS`, flags change where the unit's `// Flags:` line differs from the catalog.

## Rows of this component not applied (22, `DROPPED.tsv`)
- 0x004AA8B0 (respell/004aa8b0): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x004AA8D0 (respell/004aa8d0): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x004AA900 (respell/004aa900): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x004AA9E0 (respell/004aa9e0): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x004AAA10 (respell/004aaa10): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x008D0C50 (respell/008d0c50): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x008D0E00 (respell/008d0e00): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00D71B30 (respell/00d71b30): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00D73C70 (respell/00d73c70): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00D75060 (respell/00d75060): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00DA8970 (respell/00da8970): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00DF6010 (respell/00df6010): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00E2B090 (respell/00e2b090): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00E2E520 (respell/00e2e520): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00E39140 (respell/00e39140): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00E5E5A0 (respell/00e5e5a0): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00E5EBD0 (respell/00e5ebd0): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00E6A0B0 (respell/00e6a0b0): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00E9CB20 (respell/00e9cb20): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00EDBD80 (respell/00edbd80): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00EEC410 (respell/00eec410): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)
- 0x00F08590 (respell/00f08590): TRACKER: NEW_SPLIT 0143e8ec agree_unverified -> split_fixable ?NullString@CScriptThing@@1VCCharString@@A (004aa8b0) || ?NullString@CScriptThing@@2VCCharString@@A (01224c50)

## To land
Copy the files of `FILES.tsv`; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv`; `RELABEL.tsv` through relabel_tab.py;
`LABELS.tsv`; `DESCRIPTIVE.tsv` (add / replace / remove; a replace is used where the address already has a registry line); `CATALOG.tsv`.
