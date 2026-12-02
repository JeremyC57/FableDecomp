# wfr3 landing (2026-12-02): closure pool C18, 2 binder rows, 5 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C18/` (32 units: 2 ported, 21 header_lane, 9 held; VERDICTS one reason each). No rulings needed.

## Rows

- 0x008C48A0 `CCreatureAction_ScorpionTailPlunge::FinishAction` (u10): the row-local combat-action view moves onto the engine header and the callees take their PDB spellings (target 0x008D7430).
- 0x00AC7E10 `QuadricOptimiserInternals::COptimisedPrimitive::FindFaceTextureTangents` (u23): self respelled to the PDB `?FindFaceTextureTangents@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedFace@2@@Z`; catalog relabel to the namespaced class.

Gates: lander 2 landed; tracker exactly the 5 expected moves; pk 0 NEQ; witness 2 of 2, control 4 of 4. Purity genuine.

## Moves

- split_fixable -> agree_pdb: 0x008D7430, 0x00AC7300, 0x00AC7E10.
- split_unknown -> split_fixable (2 -> 2 spellings): 0x008D81F0 (the binder now spells the PDB `CThing&` ctor beside the landed pointer-form self), 0x008C58F0.
- agree_pdb is now 32,991.

## Checker notes

- C18-F8 (respell 0x008D81F0's self to the `CThing&` ctor) must, in the same unit, drop or inline landed 0x008E37C0's strong emission stub of that ctor (lines 123-126), or it adds an LNK2005 duplicate. The porter's link set left 0x008E37C0 out.
- 0x008C48A0's row-local CModeScorpionKingTailPlunge is modelled on CTCCreatureModeManager::CModeBase; its PDB base is CModeStandBase (engine/CModeStandBase.h). Rename-only debt C18-D2; the shared header (C18-F9) should use CModeStandBase.
