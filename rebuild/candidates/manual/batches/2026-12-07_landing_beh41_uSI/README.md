# Landing BEH41 (2026-12-07): uSI (SummonerSummonInto family), uBK (BanditKingAttack ctor + slots), uFA (five FinishAction binders)

| record | rows | kind |
|---|---|---|
| this (uSI) | 0x008CC540 Clone, 0x008CB060 FinishAction (binds the 0x008CC0B0 CModeSummonerSummon ctor), 0x008CC410 `??_G` onto engine/CCreatureAction_SummonerSummonInto.h | port / respell |
| `..._beh41_uBK` | 0x008C9410 CCreatureAction_BanditKingAttack ctor port, 0x008C94B0 IsToFaceTarget, 0x008C97E0 Clone on the new engine/CCreatureAction_BanditKingAttack.h; 0x00961790 CAIStateGroup_BanditKingCharge::Update on the new engine/CAIStateGroup_BanditKingCharge.h | port / respell |
| `..._beh41_uFA` | 0x008B69D0, 0x008B93B0, 0x008CABE0, 0x00865E20, 0x008C3F00 FinishAction selves (made-up `_Methods` / free-function / wrong-class spellings to the Ego_r + FableWin names); new engine/CCreatureAction_SummonerLightningOrbInto.h | port / respell |

## Rulings
1. **T3 retirements accepted:** nf319 / nf322 / nF325 (0x008C94B0), nf319 / nf321 (0x008B69D0) and nf324 (0x008B93B0) are closed by these
   ports (`T3_CLOSED.tsv` in uBK / uFA). nf296 (0x006925A0) is narrowed to drop 0x008CABE0; nf374 (0x00859A20) is annotated with 0x00865E20
   ported. Both stay open for their other addresses.
2. **uBK `_NATURAL_TAIL` opt-in accepted:** the BanditKingAttack header's VIRTUAL_MODEL is pack(1) with an explicit `_pad_0x116[2]`. Retail
   Clone copies only the two flag bytes, so the opt-in selects pack 4 without the pad. sizeof and every offset are unchanged.
3. **uSI binding accepted:** 0x008CC0B0 is bound to its landed self spelling (pointer form), so the address keeps one spelling until the
   ctor is ported to the PDB reference form (`NAME_FIXES.tsv`).

## Coordinator checks
Header bases unchanged since the agent's worktree. land_check pre PASS x3; land 3 + 4 + 5, 0 held. pk 0 NEQ on all 12. Witness OK. Derived
slot lines: uSI 1 and uBK 6, slotscreen kept 0 and 5 (the two `??_E` CONFLICT lines skipped); the 5 were applied
(`..._uBK/DERIVED_TABLE_CHANGES_applied.tsv`). Tracker shows exactly the 11 expected moves before and after the derived lines: 0x008CC0B0 to
agree_unverified, 0x008C9410 to split_fixable, nine to agree_pdb. agree_pdb is now 33,724.

## Open (`PRIORITY beh42`)
- The 0x008CC0B0 ctor port to the reference form.
- The other three 0x008C9410 callers 0x008C92C0 / 0x00906C60 / 0x00906E40, which emit the made-up JJ form.
- The 0x008C9670 BanditKingAttack `??_G` (made-up self).
- The BalverineLungeAttack unit 0x008CCC70 and its callers.
- The 0x0097DA40 binders 0x009624D0 / 0x0096FCD0 / 0x0096FF10.
- The public `FinishAction@CCombatActionBase` form at 0x00859A20.
- The SetKiller + OnDie unit.
- The pool (57).
