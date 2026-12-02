# wfr3 landing (2026-12-02): closure pool C12, 4 binder rows, 7 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C12/` (27 units: 4 ported, 4 header_lane, 19 held; VERDICTS one reason each).

## Rows

- 0x0070D920 `CAnimateThing::Init` (engine/CAnimateThing.h) calls SetMainAnim by its PDB spelling. The `gd_sub` / `op_del` stand-ins are gone.
- 0x00726660 std `_For_each` with the PDB functor `CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature`. The WRONGCLASS stand-in line is deleted, and the PDB pair is added.
- 0x009CFB70 on engine/CBankFile.h + CVectorMap.h calls the inherited CArray<pair<ulong, ulong>>::DeallocateUnusedMemory.
- 0x00713010 calls CActionTalkBase::GetCameraSetupPositions with the global CSubtitledMessage.

## Moves

- 0x0070D580, 0x0070D920, 0x00712340, 0x00713010, 0x00726160, 0x00726660, 0x009B7B10: split_fixable -> agree_pdb.
- agree_pdb is now 32,966.

## Pulled at landing (verifier block)

- 0x00889950 was respelled as the mutable PA `std::__copy<CBlendedEnvironmentTheme*>` instance. Retail call sites and STLport make it the const-first PB instance.
- It is queued to settle with 0x00889830 / 0x0088A520 (C12-PAPB).
- Edited batch: batches/C12h.

## Rulings

- C12-R2 (yes): include/fable_string.h serves CCharString, so u22 / u23 stay header_lane (C12-F1 / F2).

## Debt

- PlayerImpulse functor / CActionTalkBase have no header yet (C12-F5 / F6).
- The tolerance globals 0x012654E8 / 0x012654EC are agree_unverified made-up names (unchanged).
- R-WFB1-TEST mock tests.

## Gates

- land_all OK: lander 4/4, tracker exactly 7 moves, pk 0 NEQ, witness 4/4.
- purity genuine.
- T3: 4 lines closed.
- multi-target lines 21 -> 21.
