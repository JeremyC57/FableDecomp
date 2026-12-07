# Landing BEH33 (2026-12-07): uMC (0x0093E2D0, closes T3 nf305), uCG (0x0074BAA0), uSH (shop PerformAction unit), uWB (0x0082FD90)

| record | rows | kind |
|---|---|---|
| this (uMC) | 0x0093E2D0 `?Update@CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@MAEXXZ` full port onto the shared headers (existing opt-ins); binds 0x00661ED0 as `?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ` and 0x006621A0 as `?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ`; the local `??_7CIntelligentPointer@@6B@` is gone (GATE2 OK, BAD at HEAD); two made-up lines deleted | port |
| `..._beh33_uCG` | 0x0074BAA0 CTCCreatureGenerator::UpdateCreatureTrigger full port onto CTCCreatureGenerator.h's retail branch (the landed 0x0074C130 opt-in set) | port |
| `..._beh33_uSH` | 0x00849700 / 0x00849380 shop PerformAction full ports (row classes on their shared base, Ego_r members); add-only CTCInventoryItem.h `_GETMAXNUMBEROFITEMS_MEMBER`, CTCStockItem.h `_GETPRICE` (GetPrice: FableWin only, one PDB set); 3 made-up deletes, the CEventSoldItem ctor line replaced by the reference spelling (Ego_r + FableWin) | port x2 |
| `..._beh33_uWB` | 0x0082FD90 CThingAICreature::WorldUpdateBulletTime full port (the 0x00834760 recipe; add-only CThingAICreature.h `_WORLDUPDATEBULLETTIME`, C3DVector `MAGNITUDE_X_THEN_YZ`) | port |

## Rulings
1. **CEventSoldItem declared in row 0x00849380:** accepted (default). No engine header exists, so the shared-header rule does not apply; a
   new `NEntityEvents_CEventSoldItem.h` comes with the second row that needs the class.
2. **T3 nf305 0x00661ED0 closed** (`T3_CLOSED.tsv` here): its last binder 0x0093E2D0 is now a full port.

## Coordinator checks
Header bases unchanged since the agent's worktree (0378f428f1); hdrcheck2 `=same`, includer proofs 183 / 183 (uSH) and 649 / 649 (uWB).
land_check pre PASS x4; land 1 + 1 + 2 + 1, 0 held. pk PASS uCG / uSH; uMC's two findings are the 103 v 103 EQ_AMBIG
`?Reset@?$CCountedPointer@VCCreatureActionBase@@@@...` copies at 0x00668D90 / 0x00905FD0 (R-WFB1-AMBIG counts them EQ); uWB's one is the gained
`?GetMagnitude@C3DVector@@QBEMXZ` (33 v 33 NEQ at 0x00C25970, not leaf-referenced), symeq-identical (a28ac33c7985) to the copies landed
0x00986210 and 0x008E5D40 carry (uWB evidence/symeq_GetMagnitude.txt): NF532-4 identity waiver. Witness OK x4, no derived lines. Tracker exactly
the 3 expected moves (0x00661ED0, 0x004C7A70 to agree_pdb; 0x0084AF30 split_unknown -> split_fixable); agree_pdb 33,653.

## Open (`PRIORITY beh34`)
Full ports of 0x006AD9D0 / 0x006644F0 (debt); stand-in selves 0x006621A0 IsAbleToStrafe, 0x0084AF30 CEventSoldItem ctor, 0x005D9050
GetMaxNumberOfItems; the 0x013B86D5 lead; the behaviour pool (61 rows; 0x00742710 RN-W2B-1, 0x00742850 T3 nf455 b2h are held).
