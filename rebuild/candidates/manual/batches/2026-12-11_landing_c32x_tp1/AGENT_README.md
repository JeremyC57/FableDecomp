# C32X run tp1: two Codex pass 32 test-only rows (new rows), batch 1 of the 19

Rows (C32V run form, new rows; no build_candidates.ps1 entry):
| Row | Leaf | Test |
|---|---|---|
| 0x008722D0 | `?UpdateStringLength@CStringAndCageBase@NCameraModes@@ABE_NAAVC3DVector@@@Z` (NCameraModes::CStringAndCageBase::UpdateStringLength) | C32X port, links the row |
| 0x008E8E50 | `?GetStrafingAnimationName@NCreatureMode@@YI?AVCCharString@@ABVC3DVector@@0W4EMovementType@@@Z` (NCreatureMode::GetStrafingAnimationName) | C32X port, links the row |

Both names are in Ego_r and FableWin (pdb egor,fablewin). Codex's row sources are used unchanged.
This run was first built as `t1` with four rows. The name collided with the old landed run t1, so it was renamed tp1.
0x00419880 and 0x007E0F20 are held (see "Held rows" below).

## Landing order
Standalone. Land after a003d8923d (o7own, gdown, gdef, o7). No in-place unit is needed.

## Test ports (Codex test -> repo contract; runs/tp1/tests/, the same text as ovr/)
The repo verifier links the test with the row object only. Each port adds `#define FABLE_TEST_LINK_SUBJECT`, so the test takes the
row's declarations from the shared headers and does not include Codex's `<addr>.cpp`. Codex's cases and checks are unchanged. Each
port's header comment says what it adds.
- 0x008722D0: the linker-alias lines are removed (no linker pragma in a test). The two slot-31 procedures are test functions returning
  true / false (Codex aliased the landed bodies CSACCombat 0x00873480 / CStringAndCageBase 0x0069DDE0). Test models of GetObservedThing 0x0084F1B0, GetCamTools 0x0084D080 and CThing::GetPos 0x004C73D0 are added.
  Result: PASS, 7231 clamped / 4217 drifted / 4577 unchanged / 359 zero-distance, the same counts as Codex's linked run.
- 0x008E8E50: a test model of C3DVector::AccurateNormalise (0x00A14440 arithmetic), plus the repo pass line.
  Result: PASS, 16214 strafe selections, the same counts as Codex's linked run.
These models are R-HOSTMODEL debt (DEBT.tsv).

## Gates (evidence/GATES.txt)
- Grade: RELOCATION_MATCH PASS for both rows, strict and plain. Warnings: none.
- Purity: genuine for source and test. Banned text: none.
- pk_all: 008722d0 11 NOADDR; 008e8e50 2 EQ / 11 NOADDR. No NEQ.
- Gained-copy holds: 0 (evidence/GAINED.txt).
- objcheck9: 0 bad of 2.
- Link: 0 duplicates. Every definer is compiled: 008722d0 has 0 definers, 008e8e50 has 2 (fabs 0x00415A10, C3DVector::Cross 0x00C25860).
- Strong-copy check, tree e773a68e29 (worktree): the template index (fx/strongidx.py + fx/strongconf.sh) plus a grep of rebuild/src/compiled
  and rebuild/include for out-of-class non-inline definitions of the 19 non-template symbols the two objects define (C3DVector ctors and
  operators, GetMagnitude2D, Cross, Dot, GetAccurateMagnitude, IsNonZero, GFFastSqrt, GFRoot, sqrt, fabs, sqrtf, fabsf). No landed file
  holds a strong copy of any of them. The only non-row definition is the Cross owner 0x00C25860, which the link gate compiled (0 duplicates).
- Tracker: 0 moves. Both addresses are already agree_pdb in the tracker through their callers' spellings ("self unchanged").

## Manifest / catalog
MANIFEST_RELABEL.tsv relabels:
- 0x008722D0 ParticleMorph_UpdatePositionWithVelocity -> NCameraModes::CStringAndCageBase UpdateStringLength
- 0x008E8E50 GetStrafeAnimationName -> NCreatureMode GetStrafingAnimationName

The second relabel is the catalog fix that nf439 asked for. Its RESULTS.tsv holds 0x008E9110 on a RELOC_NAME warning because of it
(rebuild/candidates/manual/pending/2026-11-25_nf439_handback/p1_hold/RESULTS.tsv and NOTES.md). Landing tp1 is expected to clear that
RELOC_NAME hold (not re-run here). The T3_PORT_QUEUE family line nf439 is not settled by this run: it covers 837 rows.

## Held rows (not in this run)
0x00419880 and 0x007E0F20 have ported tests that pass (ovr/, evidence in work/run_tp1all), but their objects define symbols that landed
files already define as strong (COMDAT selection 1) copies. That would be LNK2005 debt on a Codex row.
