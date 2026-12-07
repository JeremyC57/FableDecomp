# Landing BEH44 (2026-12-07): the CCombatSequence OnCreate pass, 15 of 20 (uK1 / uK2 / uK3) and the CCombatSequenceBase next-action members (uSB)

Landing order uK1, uK2, uK3, uSB. uK3's copy of CCreatureAction_InterruptableMidAttack.h was byte-identical to uK2's.

| record | rows | kind |
|---|---|---|
| this (uK1) | 0x009068A0 / 0x009069E0 / 0x00906940 / 0x0090A0B0 / 0x0090A150 single-action OnCreate rows onto engine/CCombatAction.h (RELEASEDATA opt-in; `_INLINE_CTOR` in LeapBack.h and CombatBoast.h; CombatIdle reuses `_MAZE`) | port (self unchanged) |
| `..._beh44_uK2` | 0x009066C0 / 0x00909CB0 (InterruptableMidAttack), 0x00907750 / 0x00907840 (TrollSwipe), `_INLINE_CTOR` in both action headers | port (self unchanged) |
| `..._beh44_uK3` | 0x009064B0 / 0x00909BA0 / 0x00908A20 respelt QAEXXZ -> PDB `UAEXXZ`; 0x00908B50 ported (self unchanged); declaration-only `_CTOR` in StrafeBackward / StrafeForward / DiagonalStrafeBR / DiagonalStrafeBL / VillagerAttackKnockdown | port / respell |
| `..._beh44_uSB` | 0x008B0750 / 0x008B0780 off the made-up `CCombatSequenceBase_Retail` onto the PDB members (`_NEXTACTION` in CCombatSequenceBase.h); callee 0x00692450 -> `?ReinitialiseActionID@CCreatureActionBase@@QAEXXZ` (`_REINITIALISEACTIONID` in CCreatureActionBase.h); its counter `?StaticCurrentActionID@CCreatureActionBase@@0JA` (Ego_d carved: one PDB, used as proven); 2 replaces | port |

## Rulings
1. **`_INLINE_CTOR` opt-ins with a body accepted.** Retail expands these ctors in the callers and keeps a COMDAT copy, which an inline
   header body reproduces. The declaration-only `_CTOR` name stays free for each COMDAT copy's own row (0x00906A80 / 0x009081F0 /
   0x0097CF90, queued).
2. **0x013BA8B4's interim split state accepted.** `?g_actionid@@3KA` is replaced. The made-up `?g_NextCreatureActionID@@3JA` and
   `?NextActionID@CCreatureActionBase@@2JA` stay until 0x00693B30 / 0x00693C70 are ported.

## Coordinator checks
Header bases unchanged since the agent's worktree (1a7b94f6aa). Includer proofs: uK1 10/10, uK2 16/16, uK3 34/34, uSB 1,838/1,838. land_check
pre PASS x4; land 5 + 4 + 4 + 3, 0 held. pk 0 NEQ on all 16. Witness OK on all four.

Derived slot lines: uK1 6, uK2 9, uK3 4. slotscreen kept 10 unique; the `??_E` CONFLICTs on the made-up `??_G` selves 0x006F7FD0 /
0x006F8030 / 0x006F7FB0 / 0x009084F0 are queued, not applied. The 10 were applied (`DERIVED_TABLE_CHANGES_applied.tsv`).

Tracker shows exactly the 7 expected moves before and after the derived lines:
- 0x009064B0 / 0x00908A20 / 0x00909BA0 / 0x00692450 / 0x008B0750 / 0x008B0780 to agree_pdb.
- 0x013BA8B4 to split_fixable.

agree_pdb is now 33,754.

## Open (`PRIORITY beh45`)
- The five CCombatSequenceBase lifecycle rows 0x008B0A60 / 0x008B0AB0 / 0x008B0B10 / 0x008B0B60 / 0x008B3430.
- The ctor COMDAT copies.
- The four made-up `??_G` selves.
- 0x006926B0 IsPartOfComboChain.
- 0x00693B30 / 0x00693C70.
- The 0x008B0650 catalog label.
- 0x008CCD70 + 0x008CCC10.
- 0x00C26240.
- 0x009624D0 / 0x0096FCD0 / 0x0096FF10.
- The public FinishAction callers.
- SetKiller + OnDie.
- The pool (57).
