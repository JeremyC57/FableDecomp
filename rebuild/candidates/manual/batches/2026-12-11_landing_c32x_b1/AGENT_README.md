# C32X in-place unit batch b1: six landed rows respelt so that five Codex pass 32 rows land agreed (U1, U2, U3, U4, U5, U7)

Form: BRIEF_FIX1 in-place unit.
- `orig/` holds HEAD's sources and tests. None of these six files is touched by the landed runs r1, a868, a868c0, h12r, vtsf or d67890.
- `head/` holds the HEAD payload and `paths.tsv`.
- `rows/<addr>.cpp` is the new source for the repo path in `head/paths.tsv`. File names stay as they are.
- Tests are unchanged. The landed tests are standalone models: they do not link the row and keep their own local names.
  - 0x0091E480's test models `IsTargetFleeing` on the class.
  - 0x006AFBF0's test has a static `g_bPhysicsStateFlagsEnabled`.
  These local model names are not bound symbols and do not reach the table or the tracker; their respelling is left to a test pass.
- No header change.
- Diffs: evidence/RESPELL_<addr>.diff. Each diff changes spelling only (names, declarations, the shared-header include); no statement changes
  except U1's call (the same call, without the stand-in view).

## Units (landed row changed -> Codex row cleared; packaged = ready in runs/b1n)
| Unit | Landed row | Change | Codex row cleared | Packaged |
|---|---|---|---|---|
| U1 | 0x0091E480 IsRunnableLeaf | callee stand-in `?IsTargetFleeing@..._Methods@@QAE_NXZ` (row-local `_Methods` struct) -> `?IsEnemyRunningAway@CAIStateGroup_HoverAttack@@IBE_NXZ` via the header opt-in FABLE_RETAIL_HOVER_ENEMY_FLEEING_PASS32: `return !IsEnemyRunningAway();` | 0x0091E270 | yes |
| U2 | 0x00411250 TransferIn | callee pointer stand-in -> the PDB reference form `...QAEXAAVCPersistContext@@AAVCStringParser@@AAVCActionInputControl@@@Z` | 0x004112A0 | yes |
| U3 | 0x007AA9E0 GetValidTeleportPos | callee `?FindValidTeleportPos@...QAE...` -> PDB private `?IsValidTeleportPos@CTCAssassinRush@@AAE_NABVC3DVector@@0ABVCWorldMap@@PBVCTCPhysicsBase@@M@Z` | 0x007AA880 (tracker only) | **no**: Codex's test needs a real port (`/alternatename` plus an include of a respell-dir test) |
| U4 | 0x007C0E80 CreateShot | data `?g_bShotsEnabled@@3_NA` (descriptive) -> Ego_d PUB32 `?GEnableShots@NGlobalConsole@@3_NA` (engine/NGlobalConsole.h, FABLE_RETAIL_CREATE_SHOT_PASS32) | 0x007C0AD0 | yes |
| U5 | 0x006AFBF0 GetPhysicsStateFlags | data `?g_bPhysicsStateFlagsEnabled@@3_NA` (descriptive) -> Ego_d PUB32 `?GDisplayPhysicsDebug@@3_NA` (engine/CThingPhysicalDebugInfo.h, FABLE_RETAIL_DISPLAY_PHYSICS_DEBUG) | 0x006A64D0 | yes |
| U7 | 0x00822DF0 (self) | `?OperatorDelete_thunk_00822df0@@YIXPAX@Z` -> FableWin `?DeleteData@?$CCountedPointer@VCOldFileFormatHeightMapCell3@@@@SIXPAX@Z` (explicit instantiation; Cell3 from engine/CFileFormatBrush.h) | 0x00825E00 | yes |

## Identity
- **U1:** Ego_r 0x00941B40 and FableWin 0x02C0E090. In both, the name sits immediately before IsRunnableLeaf, as retail 0x0091E270 precedes
  0x0091E480. Codex's row 0x0091E270 defines this spelling.
- **U2:** Ego_r 0x0040D4E0 and FableWin 0x01898F80. A reference passes the same address the pointer did.
- **U3:** Ego_r 0x007AF2E0 and FableWin 0x026CE3C0. In both, the name sits immediately before GetValidTeleportPos. The private, non-const `AAE`
  comes from both PDBs.
- **U4 / U5:** Ego_d.pdb PUB32 publics (`ghidra_out/egod_carved_names.tsv`): one PDB set, used as proven. The shared headers already declare
  both names. Codex's rows 0x007C0AD0 and 0x006A64D0 read the same addresses under these names.
- **U7:** FableWin.pdb, donor 0x022478B0 (one PDB set). Codex's row 0x00825E00 stores 0x00822DF0 as the Cell3 count block's DeleteFunc; its
  relocation binds this spelling. The body is `delete static_cast<T*>(data)`, as the landed DeleteData rows have it.
  The sibling 0x00822E60 is catalogued as `CCountedPointer<COldFileFormatHeightMapCell2>::DeleteData`.

## Grades (vland --recheck-landed; ns = plain, st = strict)
See RESULTS.tsv and evidence/GRADE_*.txt.
- Every row keeps RELOCATION_MATCH PASS plain.
- 0x00822DF0 strict: LEAF_MISMATCH -> RELOCATION_MATCH.
- 0x0091E480 strict stays RELOCATION_MATCH.
- 0x00411250, 0x007AA9E0, 0x007C0E80 and 0x006AFBF0 keep their HEAD strict HEADER_POLICY. This is pre-existing (SHARED_HEADER_AVAILABLE on
  other classes) and not raised by this unit.

## Other gates
- pk_all: no new NEQ. 0x007C0E80's two NEQ, GetDef 0x0078B230 and HasTC 0x004118C0, are NEQ at HEAD too.
- Purity: genuine. Banned text: none.
- Symbol diff head -> new: only the intended stand-in -> PDB swaps.
- own_split (GATES.tsv) is unchanged from HEAD:
  - 0x007AA9E0 still emits its self `?GetValidTeleportPos@CTCAssassinRush@@QAE?AVC3DVector@@PBVCThing@@@Z`, against the PDB spelling its caller
    0x007AAC50 binds (split_fixable at HEAD, no move in the sim).
  - 0x007C0E80's self split is the T3 nf308 line.
  Neither is in this unit's scope.
- objcheck9 (plain objects, with b1 + b1n table changes): no unbound external. The three `leaf:` lines are the short-name leaf comments of
  0x00411250 / 0x007AA9E0 / 0x006AFBF0 at HEAD (HEADER_POLICY rows), which this unit does not change.

## Landing files
- **TABLE_CHANGES.tsv:** 5 `replace` lines (`OLD -> NEW`, target, witness = the respelt caller).
- **DESCRIPTIVE_CHANGES.tsv (new file kind, apply by hand):** delete the two rebuild/oracles/descriptive_names.tsv lines for 0x0137573F
  (`?g_bShotsEnabled@@3_NA`) and 0x013B83C5 (`?g_bPhysicsStateFlagsEnabled@@3_NA`). Both addresses are now PDB-proven (Ego_d).
  The tracker sim drops exactly those two lines.
- **Ghidra label (optional, no gate):** ghidra_out/labels_landing_2026-11-11bl.tsv line 17 labels 0x0137573F `g_bShotsEnabled`. Relabel it
  `NGlobalConsole::GEnableShots` to clear b1n's RELOC_NAME warn on 0x007C0AD0. 0x013B83C5 has no label line.
- **SELF_SYMBOLS.tsv:** 0x00822DF0 -> DeleteData.
- **relabel.tsv:** manifest `_global / OperatorDelete_thunk_00822df0` -> `CCountedPointer<class COldFileFormatHeightMapCell3> / DeleteData`.
- **CATALOG_CHANGES.tsv:** the auto-re-candidates.tsv name for 0x00822DF0 -> `CCountedPointer<COldFileFormatHeightMapCell3>::DeleteData`. Without
  it, the row stays catalog_standin.

## Tracker (evidence/TRACKER_SIM.tsv)
The simulation runs on the final sources and applies every change in this run: sources, table, descriptive deletes, self symbol and catalog
rename. Result: 6 moves, 0 new splits.
- 004112a0 and 007aa880: agree_unverified -> agree_pdb
- 00822df0 and 0091e270: standin -> agree_pdb
- 0137573f and 013b83c5: agree_descriptive -> agree_pdb
Landing runs/b1n on top adds no move (runs/b1n/evidence/TRACKER_SIM.tsv is the combined simulation).

## T3_PORT_QUEUE lines settled
None. The queue's lines for these addresses are `nf308 0x007C0AD0` (binder CreateShot callers) and `nf308 0x007C0E80` (binder 0x008C89D0).
Both concern other callers' CreateShot spellings, which this unit does not touch.

## Landing order
Land first, in the same commit as runs/b1n. b1n's rows define the symbols the respelt callers now call. 0x007AA880 stays undefined until its
own row lands, as it is at HEAD.
