# Landing BEH17 (2026-12-06): the CThing slot-41 unit (rs41), 0x0051EAB0's typed Interpolate (rsI), 0x004CC000 on CTCBattleCharge.h (rsBD)

| record | rows | kind |
|---|---|---|
| this (rs41) | slot 41 `OnCollision` of six classes, each self to its Ego_r + FableWin virtual spelling (RTTI: slot 41 of each class's vftable): 0x004C8DA0 CThing, 0x00839080 CThingGameObject, 0x007037D0 CThingObject (`MAE`), 0x00667310 CThingCreatureBase, 0x006AD580 CThingPlayerCreature, 0x00832840 CThingAICreature | port x6 |
| `..._beh17_rsI` | 0x0051EAB0: new CEnginePrimitivePrepareInfo.h `_INTERPOLATE` opt-in types Interpolate as CInterpolationInfo; the byte-neutral cast is gone (`landing_beh16_rsM` ruling 2) | port |
| `..._beh17_rsBD` | 0x004CC000: new CTCBattleCharge.h `_SETTHINGCOLLISIONPTR` declaration; the local CTCBattleCharge model is gone; now strict-header clean | port |

Coordinator checks: header bases unchanged since the agent's worktree (f52cc32f33). Every diff is add-only inside new `#ifdef`s that nothing
in the repo defines (the three CEnginePrimitivePrepareInfo.h size / offset asserts become `FABLE_STATIC_ASSERT_AT` at their old lines);
BEH17's includer proof 83 SAME for rsI / rsBD. Header grant recorded after the fact: CThingGameObject.h, CThingCreatureBase.h,
CThingAICreature.h and CThingPlayerCreature.h were needed by the slot-41 unit the brief assigned; no def-lane agent holds them. land_check pre
PASS x3 at HEAD 1a7e028c2c; land 8, 0 held; TABLE_CHANGES 6 replaces (the five old slot-41 spellings, and the unlanded callee 0x007C81F0 to
the Ego_r + FableWin `?OnCollision@CTCHitOnCollision@@QAEXABVC3DVector@@0AAVCThing@@@Z`). Tracker over the round exactly the 7 expected moves
(agree_pdb 33,474). pk: one NEQ debt line in 0x007037D0 (`GetSubDef<CCarryableDef>`), also NEQ in HEAD's object; witness 12 of 12 table
lines reproduced. vtgate2 GATE2 OK on every object. Made-up local names dropped: slot 54 "IsBreakable" is CThingPhysical::IsFragile, and
component 0x2A is TCI_ROTATE. No rulings were needed.

Follow-ups (`PRIORITY beh18`): CTCAssassinRush.h declarations so 0x004C8DA0 drops its last local class; CTCPerceiveThing.h out-of-line
`SetAsDirectlyAwareOfPerceivedThing` so 0x00832840 drops its local class. Not reached: slot 15, rsC, BRIEF_BEH17 item 5.

Worktree HEAD at hand-back f52cc32f33; landed on 1a7e028c2c.
