# NF536 landing (2026-11-30): twelve P6 ports and respells below `CF` (B1)

The hand-back is in `pending/2026-11-30_nf536_handback/`, and rulings NF536-1..4 are in BRIEF_NF_BATCH.md.
- **Result:** 12 rows. agree_pdb 32,214 -> 32,226. Landed with `land_all.sh`. Every name is in a PDB set; 0x00F25F10's is FableWin only
  (one PDB, used as proven).

## The rows
- **Header ports:**
  - 0x006403A0 `?AddMap@CEngineManager@@QAEXJ@Z` (F534-4).
  - 0x00A5AFA0 `?Close@CCachedFile@@UAEXXZ`.
- **Respells under NF533-1** (each class header declares the new spelling, or does not declare the member):
  - 0x0044C503 / 0x00453E2D: the CCombatAbilityAttackBase / CCombatAbilityBlockDefBase ctors, taking their enum parameters.
  - 0x00957750 `?UpdateFocusAttentionOnThingPassive@CAIStateGroupBehaviourBase@@IAE_NXZ`.
  - 0x009708A0 RemoveThingFromCoverList `IAEXPBV`.
  - 0x0097D980 `AIAction_PumpCombatActions` returning `EAIActionReturn`, from `engine/EAIAction.h`.
  - 0x00A2E920 GetDummyObject `QBEPBV`; its LowerBound callee becomes const, reproducing a table line already recorded under this row.
  - 0x00A36E70 C3DMeshObject ctor `PBVC3DMeshInfo`.
  - 0x00B38DB0 UndoMatrixConversion.
  - 0x00BD9C40 AllocVirtualAligned.
  - 0x00F25F10 `??4CArenaCreatureDef@@QAEAAV0@ABV0@@Z`.
- **Identity of the three relabelled rows** (0x00B38DB0, 0x00957750, 0x00F25F10): each new name is in a PDB set and already bound to its
  address by another landed row (0x00B396E0, 0x009578A0, 0x00F26500).
- **Pulled at landing:**
  - 0x0064E1E4 / 0x0064E24F (CDrawHealth / CDrawStamina ctors), NF536-3: they bind a `vector<CIntelligentPointer<NParticleEngine::CParticleEmitter>>::resize`
    spelling no landed object defines. 0x00657037's self is the global, allocator-less spelling, so they wait for that respell in one unit.
  - 0x00950A30 (R489-3): it models `EDragonState` locally, though `engine/CAIStateGroup_JackDragon.h` defines it.
- **Held by NF536:** R1 0x00761F40 (NF536-1), the camera ctors 0x0056E330 / 0x0069DF80 (P7 design item), 0x00A763F0 and 0x00B2AE60.
  These go to NF538 or HOLDS.

## Checks
- **land_all.sh:** pre OK; land 12, 0 held; multi-target 21 -> 21; no table changes after the pull.
- **Tracker:** against NF535's post rec dump. Exactly the 12 expected moves (split_fixable -> agree_pdb), giving agree_pdb 32,226.
- **pk:** 0 leaf-referenced NEQ; no gained copy at a table address. One reach-only NEQ (`??_GC3DMeshObject`, 0x00A36E70) is NEQ in HEAD's
  object too: debt.
- **Re-witness (slot reader):** 0 missing pairs; control 7 of 7.
- **T3:** none.
