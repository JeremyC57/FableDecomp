# runs/uMC (agent BEH33, 2026-12-07): 0x0093E2D0 ported onto the shared headers -- closes T3 nf305 0x00661ED0 -- READY (stands on HEAD alone)

| address | change | grade |
|---|---|---|
| 0x0093E2D0 | `?Update@CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@MAEXXZ` (self unchanged) full port: every row-local model (CThing, CBaseIntelligentPointer, CIntelligentPointer with its local `??_7CIntelligentPointer@@6B@`, CCountedPointer, CNavigationInput, CBrainOutput, CTCPerceiveThing, CCombatManager, CWorld, CAIBrain, CAIStateGroupBase, the two state-group classes) replaced by the shared headers | RELOCATION_MATCH PASS strict headers + strict leaf (HEAD test, PassPattern `0093e2d0_TEST PASS`); 203 / 203 instructions vs retail |

Headers: none changed. Existing opt-ins only, the 0x00972CC0 (JackOfBladesStage1::MeleeCombat) set plus
CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose.h retail branch with `_R1_DECLS` (protected virtual Update), CAIStateGroup_MeleeCombatNearbyBase.h
`_MOVE` (PEnemy, AddStrafeMode, IsStillRunnable slot 14, OnReadyToAttack slot 15), CTCPerceiveThing.h `FABLE_RETAIL_CTCPERCEIVETHING` +
`_AWARENESS` (FrameUpdate = CTCBase slot 9, the `call [eax+24h]`), and CThingCreatureBase.h `FABLE_RETAIL_GROUP_ACTION_FACING` reused for its
`IsAbleToStrafe() const` declaration (it also declares the const GetCombatManager overload and changes CIntelligentPointer::SetPointer only under
CTCTARGETINGAI_ATTACK / _ORIGINAL_SETPTR_PASS22, neither defined here).

Callee rebinds (both PDB name sets each): 0x00661ED0 `?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ` (was the made-up
`?GetCombatManager@CThing@@QAEPAVCCombatManager@@XZ`); 0x006621A0 `?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ` (Ego_r 0x0053D020 + FableWin
0x01D9D1D0; already bound, witness 0x0097E140; was the made-up `?IsInCombatMode@CThing@@QAE_NXZ`). CTCPerceiveThing slot 9 is FrameUpdate
(CTCBase.h slot list); the old row's `Refresh` was a descriptive stand-in name for that slot (no symbol: a virtual call).

Checks: pk EQ=13 NEQ=0 NOADDR=25 (HEAD object: EQ=4 NEQ=0; no NEQ gained). GATE2 OK 1/1 (the HEAD row's local `??_7CIntelligentPointer@@6B@`,
GATE2 BAD, is gone: the shared `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` is bound to 0x01237F1C, witness 0x0085ADB0). Relocation symbols
(logs/relocs.txt): 14 DEF at their landed rows; the 5 `??` are existing reloc_bindings lines (LowerBound 0x0040F020 w 0x00635080, IsAbleToStrafe
0x006621A0 w 0x0097E140, IsStopping 0x008FD010 w 0x009542B0, the CIntelligentPointer<const CThing> vftable 0x01237F1C w 0x0085ADB0, operator
delete 0x00BFE9BC w 0x00403DB0). vland WARN RELOC_NAME on 0x006621A0 (catalog label `CPersistContext_TransferableSubComponent<CCreatureStatsDef>::AreDefaultValsApplied`,
a pick-any shared body, self `?M@S@@QAEDXZ`): pre-existing, not this run's.
land_check pre (no-claim copy): PASS (no T3PORT needed: nf305 line 907 names 0x00661ED0, not this row).

Tables: TABLE_CHANGES deletes the two made-up lines witnessed only by 0x0093E2D0 (`?GetCombatManager@CThing@@...` -> 0x00661ED0,
`?IsInCombatMode@CThing@@QAE_NXZ` -> 0x006621A0). The third line it witnesses (AddStrafeMode, the PDB self of 0x0093D7A0) stays: the port still
emits it. No derived add, no relabel. EXPECTED_MOVES (trksim2 with TABLE_CHANGES applied): 0x00661ED0 split_fixable -> agree_pdb (0x006621A0
stays split_fixable on its stand-in self; not this run's).
Hand step: close T3 nf305 line 907 (T3_PORTED.tsv).
