# C32X run b1n: five Codex pass 32 rows cleared by unit batch b1 (new rows)

Rows (C32V run form, new rows; no build_candidates.ps1 entry):
| Row | Leaf | Unit | Test |
|---|---|---|---|
| 0x0091E270 | `?IsEnemyRunningAway@CAIStateGroup_HoverAttack@@IBE_NXZ` | U1 | C32X port (bucket B), links the row |
| 0x004112A0 | `?TransferIn@?$CPersistTraits@VCActionInputControl@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCActionInputControl@@@Z` | U2 | C32X port (bucket B), links the row |
| 0x007C0AD0 | `?CreateShot@NThingShot@@YIPAVCThing@@JPAV2@0PBV2@MMMABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PBVC3DVector@@PBVCRightHandedSet@@@Z` | U4 | Codex's, unchanged (includes the row) |
| 0x006A64D0 | `?DrawPreparePrimitivesForRendering@CThingPhysical@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z` | U5 | Codex's, unchanged (model-only: debt) |
| 0x00825E00 | `?ConvertPreviousUnknownVersionUp@?$CReplaceSerialise@VCOldFileFormatHeightMapCell3@@VCOldFileFormatHeightMapCell2@@@@SI?AV?$CCountedPointer@VCOldFileFormatHeightMapCell3@@@@PAX@Z` | U7 | C32X port (bucket B), links the row |

All five names are in Ego_r and FableWin (pdb egor,fablewin). Codex's sources are used unchanged.

## Landing order
**Land in the same commit as, and after, the in-place unit `runs/b1`.** b1 respells the landed callers / selves these rows bind to
(0x0091E480 -> IsEnemyRunningAway, 0x00411250 -> the reference TransferIn, 0x007C0E80 / 0x006AFBF0 -> the PDB globals, 0x00822DF0 -> the
Cell3 DeleteData). Without b1, 0x0091E270 / 0x004112A0 / 0x00822DF0 / 0x0137573F / 0x013B83C5 go to split_fixable (evidence: the single-run
line in evidence/GATES.txt); with b1 they go to agree_pdb.

## Test ports (bucket B -> repo contract; runs/b1n/tests/, the same text as ovr/)
The repo verifier links the test with the row object only. Codex's three bucket-B tests linked other objects (or used /alternatename), so each
port adds `#define FABLE_TEST_LINK_SUBJECT` (Codex's own switch: the test takes the row's declarations from the shared headers instead of
including `<addr>.cpp`) and defines in the test what the row object needs. Codex's cases and checks are unchanged. Each port's header comment
says what it adds.
- 0x0091E270: the two `/alternatename` pragmas are removed (no linker pragma in a test). Slot 15 becomes a member-function address: a model of the
  caller 0x0091E480, `return !IsEnemyRunningAway();`. Slot 70 becomes a direct call of the test's GetFacingVector.
  Test models are added for GetPItem 0x00A01B50, GetGiveUpChaseRadius 0x00744460, CThing::GetPos 0x004C73D0, GetPerceivedThing 0x007446A0 and
  GFInitMaths 0x00A0DB60. Result: 4320 cases PASS.
- 0x004112A0: unshared test models of the CCharString ctor (PBDJ), the copy and default ctors and the dtor. Result: 1944 cases PASS.
- 0x00825E00: a test model of the callee 0x00825700, with 0x00824D30 folded in. Result: 2048 conversions PASS.
These lines, and Codex's model-only 0x006A64D0 test, are R-HOSTMODEL debt (DEBT.tsv).

## Gates (evidence/GATES.txt)
- Grade: RELOCATION_MATCH PASS for all five, strict and plain.
- Purity: genuine for source and test. Banned text: none (no asm, alternatename or linker pragma).
- pk_all: EQ and NOADDR only; no NEQ.
- objcheck9:
  - at HEAD (evidence/OBJCHECK9.txt): 2 bad of 5. These are the unbound externals `?GEnableShots@NGlobalConsole@@3_NA` (007c0ad0) and
    `?GDisplayPhysicsDebug@@3_NA` (006a64d0). Both are Ego_d PUB32 names; objcheck9 reads egod_carved_names.tsv column 1, which is the record
    kind, so it does not see them.
  - with b1's and b1n's table changes and b1's self symbol (evidence/OBJCHECK9_after_b1.txt): **0 bad of 5**. b1's `replace` lines bind both
    names.
- Full-definer /FORCE link:
  - against HEAD definers: 0 duplicates, and every definer compiled.
  - again with b1's six new objects in place of their HEAD ones (evidence/LINK_with_b1.txt): own duplicates 0 for all five rows. That includes
    0x00825E00 with b1's Cell3 DeleteData object; the COMDAT is pick-any. The one duplicate in 0x007C0AD0's set, `?ToWideString@CDefString@@`
    between landed 0x00415D70 and 0x00415DD0, is between two other definers and does not involve b1 or b1n.
- vt: none.
- Grade warns (RELOC_NAME, Ghidra labels only; no gate):
  - on 0x00825E00: 0x00822DF0 is labelled OperatorDelete_thunk_00822df0. b1's relabel.tsv fixes it.
  - on 0x007C0AD0: 0x0137573F is labelled g_bShotsEnabled, from ghidra_out/labels_landing_2026-11-11bl.tsv line 17. No run file changes that
    label. Relabel it `NGlobalConsole::GEnableShots` at landing, or the warn stays.

## BOUNDS (two tail starts, BOUNDS.tsv)
- 0x006A6840 (49 B), after host 0x006A64D0.
- 0x00825F10 (14 B), after host 0x00825E00.
Each is a complete routine after the host's `ret` and int3 padding, with no reference, in manifest-gaps.tsv. It is a FUN_ placeholder: attribution
is left to its own row.

## TABLE_CHANGES (4 adds)
- `??0CThingDrawInformation@@QAE@XZ` -> 0x006A4B30
- `?DrawDebugInfo@CTCCreatureGenerator@@...` -> 0x0074BC20
- the Cell3 `DeleteData` -> 0x00822DF0
- the Cell2 `ConvertPreviousUnknownVersionUp` -> 0x00825700
The new rows' GEnableShots -> 0x0137573F and GDisplayPhysicsDebug -> 0x013B83C5 pairs are **not** added: b1's `replace` lines create them (one
`replace`, no second add).

## Tracker
- **evidence/TRACKER_SIM.tsv** (the file the lander reads): b1n's moves on top of b1. There are none, so the file holds only its header, and
  EXPECTED_MOVES.tsv is empty too.
- **evidence/TRACKER_SIM_combined_b1_b1n.tsv**: b1 + b1n together, from 3c1bb11b98, on the final sources. It applies b1's catalog rename, self
  symbol, table and descriptive changes and b1n's table adds. Result: the same six moves as runs/b1 alone, 0 new splits:
  - 004112a0 and 007aa880: agree_unverified -> agree_pdb
  - 00822df0 and 0091e270: standin -> agree_pdb
  - 0137573f and 013b83c5: agree_descriptive -> agree_pdb
- The new rows keep their HEAD status:
  - 006a64d0 and 00825e00: agree_pdb
  - 007c0ad0: split_fixable (see the T3 line below)

## T3_PORT_QUEUE lines settled
None. `nf308 0x007C0AD0` stays open: its binders 0x008F3020 / 0x00787CA5 / 0x008D5970 still call the CreateShot stand-ins. That is a caller
port, not this row.
