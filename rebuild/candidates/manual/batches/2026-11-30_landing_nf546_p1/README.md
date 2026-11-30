# NF546 landing (2026-11-30): thirty P5a rows below CF onto their headers (Clone, GetName, PeekName, single members)

The hand-back is in `pending/2026-11-30_nf546_handback/` (screen in `evidence/screen/`, slot checker in `tools/`); ruling NF546-1 is in
BRIEF_NF_BATCH.md. Batches: `_p1/` (this one) and `../2026-11-30_landing_nf546_p2/`. Result: 30 rows; agree_pdb 32,378 -> 32,408 (30 moves,
all rtti_identified -> agree_pdb). Landed with `land_all.sh` against NF545's post rec dump.

## The runs
- **P1 (22 rows):**
  - 13 CCreatureAction Clone rows and 9 CCombatSequence GetName rows. Each takes its class's engine header and the virtual PDB self.
  - Each new self equals its address's RTTI-port label (`evidence/rtti_identity.tsv`); all but 0x008B4A20 are in both PDB name sets,
    and 0x008B4A20 is one-PDB.
  - **Table:** 46 own-vftable slot pairs are added under NF546-1 (R495-2 / NF541-3).
    - 43 match their target's `self_symbols` line.
    - The other three targets (0x008B8CB0, 0x008CDD40, 0x008F2FB0) are landed rows with no `self_symbols` line. Each was checked against
      `rtti-vtables-full.tsv`, the PDB sets and the table.
  - **Edited tests:** 008b35b0, 008b45b0 and 008b3b80; the HEAD tests linked the row through the old non-virtual declaration.
- **P2 (8 rows):**
  - CEngineVSConstantLayout* PeekName x4 and CCachedFile::IsOpen;
  - CCreatureAction_PlayIntoLoopOutOfAnimation::IsUsingAnimationMovement;
  - OnAnimationLoaded x2 (GetUpFromSitting, BanditKingLunge).
  - Edited tests: 00bdbf00, 00bdb2f0 and 00bdb040.

## Not applied
The P1 re-witness derived 42 more slot pairs. They are in the pending copy as `batches/P1/DERIVED_UNAPPLIED_SLOT_PAIRS.tsv` and stay
unapplied (NF546-1 / RHP25-5, DEBT):
- 13 pairs whose symbol equals the target's name sit only in a base vftable. They are left to the base vftable's own landed witness.
- 29 are `??_E` names, or spellings at rtti_identified targets that do not equal the target's self.

## Before landing
- **Marker:** written by hand first.
- **T3:** none.
- **Cross-check against NF545:** NF545's 16 old selves appear in no file under the runs.
- **pk evidence:** no `leaf=y` NEQ.

## Checks
- **land_all.sh pre:** OK on both runs. The stale stage confirmed orig/ (44 + 16 files) equals HEAD after NF545, and the payload is fresh.
- **Land:** 22 + 8 landed, 0 held; multi-target lines 21 -> 21.
- **Tracker:** exactly the 30 expected moves; agree_pdb 32,408.
- **pk:**
  - 0 leaf-referenced NEQ and 0 reach-only NEQ.
  - The gained copy ctors, dtors and `??_G` that are not EQ are NOADDR, `leaf n / reach n` (R524-1).
- **Re-witness:**
  - P1: 0 missing pairs; 49 of 49 table lines reproduced, 46 of them through a slot.
  - P2: 0 missing pairs; the table holds no line witnessed by P2's rows.
