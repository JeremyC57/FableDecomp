# C_KRAKEN_1: the class tables of the thirteen Kraken actions are whole, and the actions share one source file

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

78 rows. 63 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_KRAKEN_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00923CD0 | `void CCreatureAction_KrakenLowAttackInto::OnAnimationLoaded(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowAttackInto::OnAnimationLoaded(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00923CF0 | `void CCreatureAction_KrakenRiseUp::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_KrakenRiseUp::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00923DA0 | `void CCreatureAction_KrakenRiseUp::FinishAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenRiseUp::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00923E10 | `void CCreatureAction_KrakenReturnToWater::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_KrakenReturnToWater::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00923EC0 | `void CCreatureAction_KrakenReturnToWater::FinishAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenReturnToWater::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00923F60 | `void CCreatureAction_KrakenLowAttackOutOf::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowAttackOutOf::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00923FD0 | `void CCreatureAction_KrakenLowAttackLoop::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowAttackLoop::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924040 | `void CCreatureAction_KrakenLowAttackLoop::FrameUpdate(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowAttackLoop::FrameUpdate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009240C0 | `void `anonymous namespace'::CCreatureAction_KrakenLowAttackInto::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowAttackInto::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924120 | `void CCreatureAction_KrakenLowAttackInto::PerformAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowAttackInto::PerformAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924180 | `void CCreatureAction_KrakenLowChargeLoop::FrameUpdate(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowChargeLoop::FrameUpdate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924200 | `void `anonymous namespace'::CCreatureAction_KrakenLowPoseInto::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowPoseInto::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924260 | `void CCreatureAction_KrakenHighAttackLoop::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_KrakenHighAttackLoop::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009242D0 | `void CCreatureAction_KrakenHighAttackLoop::FrameUpdate(void)` | `void `anonymous namespace'::CCreatureAction_KrakenHighAttackLoop::FrameUpdate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924350 | `void `anonymous namespace'::CCreatureAction_KrakenHighAttackInto::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_KrakenHighAttackInto::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009243B0 | `void CCreatureAction_KrakenHighAttackOutOf::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_KrakenHighAttackOutOf::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924520 | `void `anonymous namespace'::CCreatureAction_KrakenLowAttackLoop::FinishAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowAttackLoop::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924670 | `void CCreatureAction_KrakenLowAttackInto::FinishAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowAttackInto::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924720 | `void CCreatureAction_KrakenLowChargeLoop::FinishAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowChargeLoop::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924880 | `void CCreatureAction_KrakenLowPoseInto::FinishAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenLowPoseInto::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924930 | `void `anonymous namespace'::CCreatureAction_KrakenHighAttackLoop::FinishAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenHighAttackLoop::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924A90 | `void CCreatureAction_KrakenHighAttackInto::FinishAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenHighAttackInto::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924B40 | `void CCreatureAction_KrakenRoarInto::FinishAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenRoarInto::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00924B90 | `void `anonymous namespace'::CCreatureAction_KrakenRoarLoop::FinishAction(void)` | `void `anonymous namespace'::CCreatureAction_KrakenRoarLoop::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925330 | `CCreatureAction_KrakenRiseUp::CCreatureAction_KrakenRiseUp(CThingCreatureBase *, CThing *)` | ``anonymous namespace'::CCreatureAction_KrakenRiseUp::CCreatureAction_KrakenRiseUp(CThingCreatureBase &, CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009253C0 | `CCreatureAction_KrakenReturnToWater::CCreatureAction_KrakenReturnToWater(CThingCreature...` | ``anonymous namespace'::CCreatureAction_KrakenReturnToWater::CCreatureAction_KrakenReturnToWater(CThingCreatureBase &)` | FableWin.pdb, Ego_d.pdb |
| 0x00925440 | `CCreatureAction_KrakenLowPoseInto::CCreatureAction_KrakenLowPoseInto(CThingCreatureBase...` | ``anonymous namespace'::CCreatureAction_KrakenLowPoseInto::CCreatureAction_KrakenLowPoseInto(CThingCreatureBase &, CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009254C0 | `CCreatureAction_KrakenLowChargeLoop::CCreatureAction_KrakenLowChargeLoop(CThingCreature...` | ``anonymous namespace'::CCreatureAction_KrakenLowChargeLoop::CCreatureAction_KrakenLowChargeLoop(CThingCreatureBase &, CThing &, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925560 | `CCreatureAction_KrakenLowAttackInto::CCreatureAction_KrakenLowAttackInto(CThingCreature...` | ``anonymous namespace'::CCreatureAction_KrakenLowAttackInto::CCreatureAction_KrakenLowAttackInto(CThingCreatureBase &, CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009255E0 | `CCreatureAction_KrakenLowAttackLoop::CCreatureAction_KrakenLowAttackLoop(CThingCreature...` | ``anonymous namespace'::CCreatureAction_KrakenLowAttackLoop::CCreatureAction_KrakenLowAttackLoop(CThingCreatureBase &, CThing &, long, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925680 | `CCreatureAction_KrakenLowAttackOutOf::CCreatureAction_KrakenLowAttackOutOf(CThingCreatu...` | ``anonymous namespace'::CCreatureAction_KrakenLowAttackOutOf::CCreatureAction_KrakenLowAttackOutOf(CThingCreatureBase &)` | FableWin.pdb, Ego_d.pdb |
| 0x00925700 | `CCreatureAction_KrakenHighAttackInto::CCreatureAction_KrakenHighAttackInto(CThingCreatu...` | ``anonymous namespace'::CCreatureAction_KrakenHighAttackInto::CCreatureAction_KrakenHighAttackInto(CThingCreatureBase &, CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925780 | ``anonymous namespace'::CCreatureAction_KrakenHighAttackLoop::CCreatureAction_KrakenHigh...` | ``anonymous namespace'::CCreatureAction_KrakenHighAttackLoop::CCreatureAction_KrakenHighAttackLoop(CThingCreatureBase &, CThing &, long, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925820 | `CCreatureAction_KrakenHighAttackOutOf::CCreatureAction_KrakenHighAttackOutOf(CThingCrea...` | ``anonymous namespace'::CCreatureAction_KrakenHighAttackOutOf::CCreatureAction_KrakenHighAttackOutOf(CThingCreatureBase &)` | FableWin.pdb, Ego_d.pdb |
| 0x009258A0 | `CCreatureAction_KrakenRoarInto::CCreatureAction_KrakenRoarInto(CThingCreatureBase *)` | ``anonymous namespace'::CCreatureAction_KrakenRoarInto::CCreatureAction_KrakenRoarInto(CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925920 | ``anonymous namespace'::CCreatureAction_KrakenRoarLoop::CCreatureAction_KrakenRoarLoop(C...` | ``anonymous namespace'::CCreatureAction_KrakenRoarLoop::CCreatureAction_KrakenRoarLoop(CThingCreatureBase &, long)` | FableWin.pdb, Ego_d.pdb |
| 0x009259B0 | `CCreatureAction_KrakenRoarOutOf::CCreatureAction_KrakenRoarOutOf(CThingCreatureBase *)` | ``anonymous namespace'::CCreatureAction_KrakenRoarOutOf::CCreatureAction_KrakenRoarOutOf(CThingCreatureBase &)` | FableWin.pdb, Ego_d.pdb |
| 0x00925A70 | `void * CCreatureAction_KrakenRiseUp_scalar_deleting_destructor(CCreatureAction_KrakenRi...` | `void * `anonymous namespace'::CCreatureAction_KrakenRiseUp::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925A90 | `void * CCreatureAction_KrakenReturnToWater_scalar_deleting_destructor(CCreatureAction_K...` | `void * `anonymous namespace'::CCreatureAction_KrakenReturnToWater::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925AB0 | `void * CCreatureAction_KrakenLowPoseInto_scalar_deleting_destructor(CCreatureAction_Kra...` | `void * `anonymous namespace'::CCreatureAction_KrakenLowPoseInto::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925AD0 | `void * CCreatureAction_KrakenLowChargeLoop_scalar_deleting_destructor(CCreatureAction_K...` | `void * `anonymous namespace'::CCreatureAction_KrakenLowChargeLoop::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925AF0 | `void * CCreatureAction_KrakenLowAttackInto_scalar_deleting_destructor(CCreatureAction_K...` | `void * `anonymous namespace'::CCreatureAction_KrakenLowAttackInto::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925B10 | `void * CCreatureAction_KrakenLowAttackLoop_scalar_deleting_destructor(CCreatureAction_K...` | `void * `anonymous namespace'::CCreatureAction_KrakenLowAttackLoop::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925B30 | `void * CCreatureAction_KrakenLowAttackOutOf_scalar_deleting_destructor(CCreatureAction_...` | `void * `anonymous namespace'::CCreatureAction_KrakenLowAttackOutOf::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925B50 | `void * CCreatureAction_KrakenHighAttackInto_scalar_deleting_destructor(CCreatureAction_...` | `void * `anonymous namespace'::CCreatureAction_KrakenHighAttackInto::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925B70 | `void * CCreatureAction_KrakenHighAttackLoop_scalar_deleting_destructor(CCreatureAction_...` | `void * `anonymous namespace'::CCreatureAction_KrakenHighAttackLoop::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925B90 | `void * CCreatureAction_KrakenHighAttackOutOf_scalar_deleting_destructor(CCreatureAction...` | `void * `anonymous namespace'::CCreatureAction_KrakenHighAttackOutOf::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925BB0 | `void * CCreatureAction_KrakenRoarInto_scalar_deleting_destructor(CCreatureAction_Kraken...` | `void * `anonymous namespace'::CCreatureAction_KrakenRoarInto::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925BD0 | `void * CCreatureAction_KrakenRoarLoop_scalar_deleting_destructor(CCreatureAction_Kraken...` | `void * `anonymous namespace'::CCreatureAction_KrakenRoarLoop::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925BF0 | `void * CCreatureAction_KrakenRoarOutOf_scalar_deleting_destructor(CCreatureAction_Krake...` | `void * `anonymous namespace'::CCreatureAction_KrakenRoarOutOf::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925C80 | `CCombatActionBase * CCreatureAction_KrakenRiseUp::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenRiseUp::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925CB0 | `CCombatActionBase * CCreatureAction_KrakenReturnToWater::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenReturnToWater::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925CE0 | `CCombatActionBase * CCreatureAction_KrakenLowPoseInto::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenLowPoseInto::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925D10 | `CBase_0062f3b0 * CCreatureAction_KrakenLowChargeLoop::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenLowChargeLoop::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925D60 | `CCombatActionBase * CCreatureAction_KrakenLowAttackInto::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenLowAttackInto::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925D90 | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenLowAttackLoop::Clone...` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenLowAttackLoop::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925DE0 | `CCombatActionBase * CCreatureAction_KrakenLowAttackOutOf::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenLowAttackOutOf::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925E10 | `CCombatActionBase * CCreatureAction_KrakenHighAttackInto::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenHighAttackInto::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925E40 | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenHighAttackLoop::Clon...` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenHighAttackLoop::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925E90 | `CCombatActionBase * CCreatureAction_KrakenHighAttackOutOf::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenHighAttackOutOf::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925EC0 | `CCombatActionBase * CCreatureAction_KrakenRoarInto::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenRoarInto::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925EF0 | `CBase_0062f3b0 * CCreatureAction_KrakenRoarLoop::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenRoarLoop::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00925F30 | `CCombatActionBase * CCreatureAction_KrakenRoarOutOf::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_KrakenRoarOutOf::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0062F3B0 | `CCombatActionBase::CCombatActionBase(CCombatActionBase const &)` | 0x00925D10, 0x00925EF0 |
| 0x00857F30 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase &, CThing &, long, CSoundPair const &)` | 0x00925330, 0x00925440, 0x009254C0, 0x00925560, 0x009255E0, 0x00925700 |
| 0x00925330 | ``anonymous namespace'::CCreatureAction_KrakenRiseUp::CCreatureAction_KrakenRiseUp(CThingCreatureBase &, CThing &)` | 0x00924C70 |
| 0x00925440 | ``anonymous namespace'::CCreatureAction_KrakenLowPoseInto::CCreatureAction_KrakenLowPoseInto(CThingCreatureBase &, CTh...` | 0x00924C70 |
| 0x009254C0 | ``anonymous namespace'::CCreatureAction_KrakenLowChargeLoop::CCreatureAction_KrakenLowChargeLoop(CThingCreatureBase &,...` | 0x00924720, 0x00924880 |
| 0x00925560 | ``anonymous namespace'::CCreatureAction_KrakenLowAttackInto::CCreatureAction_KrakenLowAttackInto(CThingCreatureBase &,...` | 0x00924720 |
| 0x009255E0 | ``anonymous namespace'::CCreatureAction_KrakenLowAttackLoop::CCreatureAction_KrakenLowAttackLoop(CThingCreatureBase &,...` | 0x00924670 |
| 0x00925680 | ``anonymous namespace'::CCreatureAction_KrakenLowAttackOutOf::CCreatureAction_KrakenLowAttackOutOf(CThingCreatureBase &)` | 0x00924670, 0x00924720, 0x00924880 |
| 0x00925700 | ``anonymous namespace'::CCreatureAction_KrakenHighAttackInto::CCreatureAction_KrakenHighAttackInto(CThingCreatureBase ...` | 0x00924C70 |
| 0x00925820 | ``anonymous namespace'::CCreatureAction_KrakenHighAttackOutOf::CCreatureAction_KrakenHighAttackOutOf(CThingCreatureBas...` | 0x00924A90 |
| 0x009258A0 | ``anonymous namespace'::CCreatureAction_KrakenRoarInto::CCreatureAction_KrakenRoarInto(CThingCreatureBase &)` | 0x00924C70 |
| 0x01290594 | `const `anonymous namespace'::CCreatureAction_KrakenRiseUp::`vftable'` | 0x00925330, 0x00925C80 |
| 0x012906F4 | `const `anonymous namespace'::CCreatureAction_KrakenReturnToWater::`vftable'` | 0x00924C70, 0x009253C0, 0x00925CB0 |
| 0x01290854 | `const `anonymous namespace'::CCreatureAction_KrakenLowPoseInto::`vftable'` | 0x00925440, 0x00925CE0 |
| 0x012909C4 | `const `anonymous namespace'::CCreatureAction_KrakenLowChargeLoop::`vftable'` | 0x009254C0, 0x00925D10 |
| 0x01290B0C | `const `anonymous namespace'::CCreatureAction_KrakenLowAttackInto::`vftable'` | 0x00925560, 0x00925D60 |
| 0x01290C64 | `const `anonymous namespace'::CCreatureAction_KrakenLowAttackLoop::`vftable'` | 0x009255E0 |
| 0x01290DBC | `const `anonymous namespace'::CCreatureAction_KrakenLowAttackOutOf::`vftable'` | 0x00925680, 0x00925DE0 |
| 0x01290F1C | `const `anonymous namespace'::CCreatureAction_KrakenHighAttackInto::`vftable'` | 0x00925700, 0x00925E10 |
| 0x012911DC | `const `anonymous namespace'::CCreatureAction_KrakenHighAttackOutOf::`vftable'` | 0x00925820, 0x00925E90 |
| 0x0129133C | `const `anonymous namespace'::CCreatureAction_KrakenRoarInto::`vftable'` | 0x009258A0, 0x00925EC0 |
| 0x01291494 | `const `anonymous namespace'::CCreatureAction_KrakenRoarLoop::`vftable'` | 0x00925EF0 |
| 0x012915EC | `const `anonymous namespace'::CCreatureAction_KrakenRoarOutOf::`vftable'` | 0x009259B0, 0x00925F30 |

**Not a plain rename.** The rows wrote the class tables of thirteen actions of the Kraken with too few slots or with wrong functions in them, because each row had its own small copy of the class. The kit writes each table whole, 81 slots as in Fable.exe.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows that wrote it at HEAD |
|---|---|---|---|---|---|---|
| 0x01290594 | CCreatureAction_KrakenRiseUp | 81 | 1 | 1 | 81 | 0x00925330 0x00925C80 |
| 0x012906F4 | CCreatureAction_KrakenReturnToWater | 81 | 1, 70 | 1, 31 | 81 | 0x00924C70 0x009253C0 0x00925CB0 |
| 0x01290854 | CCreatureAction_KrakenLowPoseInto | 81 | 1 | 1 | 81 | 0x00925440 0x00925CE0 |
| 0x012909C4 | CCreatureAction_KrakenLowChargeLoop | 81 | 1 | 1 | 81 | 0x009254C0 0x00925D10 |
| 0x01290B0C | CCreatureAction_KrakenLowAttackInto | 81 | 1 | 1 | 81 | 0x00925560 0x00925D60 |
| 0x01290C64 | CCreatureAction_KrakenLowAttackLoop | 81 | 1, 2 | 1 | 81 | 0x009255E0 0x00925D90 |
| 0x01290DBC | CCreatureAction_KrakenLowAttackOutOf | 81 | 1 | 1 | 81 | 0x00925680 0x00925DE0 |
| 0x01290F1C | CCreatureAction_KrakenHighAttackInto | 81 | 1 | 1 | 81 | 0x00925700 0x00925E10 |
| 0x0129107C | CCreatureAction_KrakenHighAttackLoop | 81 | 1, 2 | 1 | 81 | 0x00925780 0x00925E40 |
| 0x012911DC | CCreatureAction_KrakenHighAttackOutOf | 81 | 1 | 1 | 81 | 0x00925820 0x00925E90 |
| 0x0129133C | CCreatureAction_KrakenRoarInto | 81 | 1 | 1 | 81 | 0x009258A0 0x00925EC0 |
| 0x01291494 | CCreatureAction_KrakenRoarLoop | 81 | 1 | 0, 1 | 81 | 0x00925920 0x00925EF0 |
| 0x012915EC | CCreatureAction_KrakenRoarOutOf | 81 | 1 | 1 | 81 | 0x009259B0 0x00925F30 |

**The classes are private to one source file.** Ego_r.pdb, FableWin.pdb and Ego_d.pdb have the action classes in an unnamed namespace, and their functions in one object file, ai_state_group_kraken_attack.obj. So the unit is that file: the row 0x00923CD0 now holds every landed function of the namespace that is written in source, in the order of Fable.exe. The other rows of the actions include it and add no code. The deleting destructors 0x00925A70 to 0x00925BF0 are written by the compiler beside the class tables.

**How the caller reaches these functions.** 0x00924C70 (CAIStateGroup_KrakenAttack::Update) constructs the actions. A name of an unnamed namespace holds a hash of the file it is compiled in, so a caller in another file could not be linked to these constructors. The row includes the file of 0x00923CD0, as in the game, where all of this is one object. The calls between the actions themselves are inside that file. No call depends on the table line alone.

**NOHOME_BOOK.tsv.** Every row of the unit makes the thirteen deleting destructors of the namespace again, each under the hash of its own object, so step 5 finds no home for the copy that a row reaches. The thirteen lines give the address of each home, as for CShaderStats in B_SHADERSTATS_1. The gate then compares each copy with Fable.exe at that address, and the row at the address has the same name.

**The hash in the names.** Names of this namespace take `?A0x29922355`, the one in Fable.exe's own RTTI names of the thirteen classes; the PDBs have `?A0xe2035276`, of their own builds. The rule is A's, log entry of 2026-12-25 13:55 UTC, now in EXTRA_RULES.md. 10 rows had another hash. Only the hash changes there, and in two lines of reloc_bindings.tsv (the constructors 0x009255E0 and 0x00925680 as called by 0x00924520):

| Row | Hash before | Name now |
|---|---|---|
| 0x009240C0 | ?A0x9f89135e | `?Initialise@CCreatureAction_KrakenLowAttackInto@?A0x29922355@@UAEXXZ` |
| 0x00924200 | ?A0xfa3c0b58 | `?Initialise@CCreatureAction_KrakenLowPoseInto@?A0x29922355@@UAEXXZ` |
| 0x00924350 | ?A0x99513234 | `?Initialise@CCreatureAction_KrakenHighAttackInto@?A0x29922355@@UAEXXZ` |
| 0x00924520 | ?A0xc0544a40 | `?FinishAction@CCreatureAction_KrakenLowAttackLoop@?A0x29922355@@UAEXXZ` |
| 0x00924930 | ?A0xe2035276 | `?FinishAction@CCreatureAction_KrakenHighAttackLoop@?A0x29922355@@UAEXXZ` |
| 0x00924B90 | ?A0xe2035276 | `?FinishAction@CCreatureAction_KrakenRoarLoop@?A0x29922355@@UAEXXZ` |
| 0x00925780 | ?A0xfea79a3a | `??0CCreatureAction_KrakenHighAttackLoop@?A0x29922355@@QAE@AAVCThingCreatureBase@@AAVCThing@@J_N@Z` |
| 0x00925920 | ?A0xfaca95fc | `??0CCreatureAction_KrakenRoarLoop@?A0x29922355@@QAE@AAVCThingCreatureBase@@J@Z` |
| 0x00925D90 | ?A0x349c5337 | `?Clone@CCreatureAction_KrakenLowAttackLoop@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925E40 | ?A0x170dbb73 | `?Clone@CCreatureAction_KrakenHighAttackLoop@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |

15 rows have the right name at HEAD and keep it: 0x00924C70, 0x00925390, 0x009253A0, 0x00925420, 0x009254A0, 0x00925540, 0x009255C0, 0x00925660, 0x009256E0, 0x00925760, 0x00925800, 0x00925880, 0x00925900, 0x00925990, 0x00925A10. In all of them but 0x00924C70, whose class is not in the namespace, the hash in the `// Leaf:` line changes; it came from the folder the row was built in. LEAFEQ.tsv holds the names without the digits.

**Renamed homes.** 53 functions take the name that the PDBs have; the class scope, the parameter types or the kind of function were wrong or made up:

| Row | Name before | Name now |
|---|---|---|
| 0x00923CD0 | `?OnAnimationLoaded@CCreatureAction_KrakenLowAttackInto@@UAEXXZ` | `?OnAnimationLoaded@CCreatureAction_KrakenLowAttackInto@?A0x29922355@@UAEXXZ` |
| 0x00923CF0 | `?Initialise@CCreatureAction_KrakenRiseUp@@UAEXXZ` | `?Initialise@CCreatureAction_KrakenRiseUp@?A0x29922355@@UAEXXZ` |
| 0x00923DA0 | `?FinishAction@CCreatureAction_KrakenRiseUp@@UAEXXZ` | `?FinishAction@CCreatureAction_KrakenRiseUp@?A0x29922355@@UAEXXZ` |
| 0x00923E10 | `?Initialise@CCreatureAction_KrakenReturnToWater@@UAEXXZ` | `?Initialise@CCreatureAction_KrakenReturnToWater@?A0x29922355@@UAEXXZ` |
| 0x00923EC0 | `?FinishAction@CCreatureAction_KrakenReturnToWater@@UAEXXZ` | `?FinishAction@CCreatureAction_KrakenReturnToWater@?A0x29922355@@UAEXXZ` |
| 0x00923F60 | `?Initialise@CCreatureAction_KrakenLowAttackOutOf@@UAEXXZ` | `?Initialise@CCreatureAction_KrakenLowAttackOutOf@?A0x29922355@@UAEXXZ` |
| 0x00923FD0 | `?Initialise@CCreatureAction_KrakenLowAttackLoop@@UAEXXZ` | `?Initialise@CCreatureAction_KrakenLowAttackLoop@?A0x29922355@@UAEXXZ` |
| 0x00924040 | `?FrameUpdate@CCreatureAction_KrakenLowAttackLoop@@UAEXXZ` | `?FrameUpdate@CCreatureAction_KrakenLowAttackLoop@?A0x29922355@@UAEXXZ` |
| 0x00924120 | `?PerformAction@CCreatureAction_KrakenLowAttackInto@@UAEXXZ` | `?PerformAction@CCreatureAction_KrakenLowAttackInto@?A0x29922355@@UAEXXZ` |
| 0x00924180 | `?FrameUpdate@CCreatureAction_KrakenLowChargeLoop@@UAEXXZ` | `?FrameUpdate@CCreatureAction_KrakenLowChargeLoop@?A0x29922355@@UAEXXZ` |
| 0x00924260 | `?Initialise@CCreatureAction_KrakenHighAttackLoop@@UAEXXZ` | `?Initialise@CCreatureAction_KrakenHighAttackLoop@?A0x29922355@@UAEXXZ` |
| 0x009242D0 | `?FrameUpdate@CCreatureAction_KrakenHighAttackLoop@@UAEXXZ` | `?FrameUpdate@CCreatureAction_KrakenHighAttackLoop@?A0x29922355@@UAEXXZ` |
| 0x009243B0 | `?Initialise@CCreatureAction_KrakenHighAttackOutOf@@UAEXXZ` | `?Initialise@CCreatureAction_KrakenHighAttackOutOf@?A0x29922355@@UAEXXZ` |
| 0x00924670 | `?FinishAction@CCreatureAction_KrakenLowAttackInto@@UAEXXZ` | `?FinishAction@CCreatureAction_KrakenLowAttackInto@?A0x29922355@@UAEXXZ` |
| 0x00924720 | `?FinishAction@CCreatureAction_KrakenLowChargeLoop@@UAEXXZ` | `?FinishAction@CCreatureAction_KrakenLowChargeLoop@?A0x29922355@@UAEXXZ` |
| 0x00924880 | `?FinishAction@CCreatureAction_KrakenLowPoseInto@@UAEXXZ` | `?FinishAction@CCreatureAction_KrakenLowPoseInto@?A0x29922355@@UAEXXZ` |
| 0x00924A90 | `?FinishAction@CCreatureAction_KrakenHighAttackInto@@UAEXXZ` | `?FinishAction@CCreatureAction_KrakenHighAttackInto@?A0x29922355@@UAEXXZ` |
| 0x00924B40 | `?FinishAction@CCreatureAction_KrakenRoarInto@@UAEXXZ` | `?FinishAction@CCreatureAction_KrakenRoarInto@?A0x29922355@@UAEXXZ` |
| 0x00925330 | `??0CCreatureAction_KrakenRiseUp@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_KrakenRiseUp@?A0x29922355@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x009253C0 | `??0CCreatureAction_KrakenReturnToWater@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_KrakenReturnToWater@?A0x29922355@@QAE@AAVCThingCreatureBase@@@Z` |
| 0x00925440 | `??0CCreatureAction_KrakenLowPoseInto@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_KrakenLowPoseInto@?A0x29922355@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x009254C0 | `??0CCreatureAction_KrakenLowChargeLoop@@QAE@PAVCThingCreatureBase@@PAVCThing@@J@Z` | `??0CCreatureAction_KrakenLowChargeLoop@?A0x29922355@@QAE@AAVCThingCreatureBase@@AAVCThing@@J@Z` |
| 0x00925560 | `??0CCreatureAction_KrakenLowAttackInto@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_KrakenLowAttackInto@?A0x29922355@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x009255E0 | `??0CCreatureAction_KrakenLowAttackLoop@@QAE@PAVCThingCreatureBase@@PAVCThing@@J_N@Z` | `??0CCreatureAction_KrakenLowAttackLoop@?A0x29922355@@QAE@AAVCThingCreatureBase@@AAVCThing@@J_N@Z` |
| 0x00925680 | `??0CCreatureAction_KrakenLowAttackOutOf@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_KrakenLowAttackOutOf@?A0x29922355@@QAE@AAVCThingCreatureBase@@@Z` |
| 0x00925700 | `??0CCreatureAction_KrakenHighAttackInto@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_KrakenHighAttackInto@?A0x29922355@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x00925820 | `??0CCreatureAction_KrakenHighAttackOutOf@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_KrakenHighAttackOutOf@?A0x29922355@@QAE@AAVCThingCreatureBase@@@Z` |
| 0x009258A0 | `??0CCreatureAction_KrakenRoarInto@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_KrakenRoarInto@?A0x29922355@@QAE@AAVCThingCreatureBase@@@Z` |
| 0x009259B0 | `??0CCreatureAction_KrakenRoarOutOf@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_KrakenRoarOutOf@?A0x29922355@@QAE@AAVCThingCreatureBase@@@Z` |
| 0x00925A70 | `?CCreatureAction_KrakenRiseUp_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenRiseUp@@HI@Z` | `??_GCCreatureAction_KrakenRiseUp@?A0x29922355@@UAEPAXI@Z` |
| 0x00925A90 | `?CCreatureAction_KrakenReturnToWater_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenReturnToWater@@HI@Z` | `??_GCCreatureAction_KrakenReturnToWater@?A0x29922355@@UAEPAXI@Z` |
| 0x00925AB0 | `?CCreatureAction_KrakenLowPoseInto_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenLowPoseInto@@HI@Z` | `??_GCCreatureAction_KrakenLowPoseInto@?A0x29922355@@UAEPAXI@Z` |
| 0x00925AD0 | `?CCreatureAction_KrakenLowChargeLoop_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenLowChargeLoop@@HI@Z` | `??_GCCreatureAction_KrakenLowChargeLoop@?A0x29922355@@UAEPAXI@Z` |
| 0x00925AF0 | `?CCreatureAction_KrakenLowAttackInto_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenLowAttackInto@@HI@Z` | `??_GCCreatureAction_KrakenLowAttackInto@?A0x29922355@@UAEPAXI@Z` |
| 0x00925B10 | `?CCreatureAction_KrakenLowAttackLoop_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenLowAttackLoop@@HI@Z` | `??_GCCreatureAction_KrakenLowAttackLoop@?A0x29922355@@UAEPAXI@Z` |
| 0x00925B30 | `?CCreatureAction_KrakenLowAttackOutOf_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenLowAttackOutOf@@HI@Z` | `??_GCCreatureAction_KrakenLowAttackOutOf@?A0x29922355@@UAEPAXI@Z` |
| 0x00925B50 | `?CCreatureAction_KrakenHighAttackInto_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenHighAttackInto@@HI@Z` | `??_GCCreatureAction_KrakenHighAttackInto@?A0x29922355@@UAEPAXI@Z` |
| 0x00925B70 | `?CCreatureAction_KrakenHighAttackLoop_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenHighAttackLoop@@HI@Z` | `??_GCCreatureAction_KrakenHighAttackLoop@?A0x29922355@@UAEPAXI@Z` |
| 0x00925B90 | `?CCreatureAction_KrakenHighAttackOutOf_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenHighAttackOutOf@@HI@Z` | `??_GCCreatureAction_KrakenHighAttackOutOf@?A0x29922355@@UAEPAXI@Z` |
| 0x00925BB0 | `?CCreatureAction_KrakenRoarInto_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenRoarInto@@HI@Z` | `??_GCCreatureAction_KrakenRoarInto@?A0x29922355@@UAEPAXI@Z` |
| 0x00925BD0 | `?CCreatureAction_KrakenRoarLoop_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenRoarLoop@@HI@Z` | `??_GCCreatureAction_KrakenRoarLoop@?A0x29922355@@UAEPAXI@Z` |
| 0x00925BF0 | `?CCreatureAction_KrakenRoarOutOf_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_KrakenRoarOutOf@@HI@Z` | `??_GCCreatureAction_KrakenRoarOutOf@?A0x29922355@@UAEPAXI@Z` |
| 0x00925C80 | `?Clone@CCreatureAction_KrakenRiseUp@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_KrakenRiseUp@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925CB0 | `?Clone@CCreatureAction_KrakenReturnToWater@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_KrakenReturnToWater@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925CE0 | `?Clone@CCreatureAction_KrakenLowPoseInto@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_KrakenLowPoseInto@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925D10 | `?Clone@CCreatureAction_KrakenLowChargeLoop@@QAEPAUCBase_0062f3b0@@XZ` | `?Clone@CCreatureAction_KrakenLowChargeLoop@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925D60 | `?Clone@CCreatureAction_KrakenLowAttackInto@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_KrakenLowAttackInto@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925DE0 | `?Clone@CCreatureAction_KrakenLowAttackOutOf@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_KrakenLowAttackOutOf@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925E10 | `?Clone@CCreatureAction_KrakenHighAttackInto@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_KrakenHighAttackInto@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925E90 | `?Clone@CCreatureAction_KrakenHighAttackOutOf@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_KrakenHighAttackOutOf@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925EC0 | `?Clone@CCreatureAction_KrakenRoarInto@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_KrakenRoarInto@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925EF0 | `?Clone@CCreatureAction_KrakenRoarLoop@@QAEPAUCBase_0062f3b0@@XZ` | `?Clone@CCreatureAction_KrakenRoarLoop@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00925F30 | `?Clone@CCreatureAction_KrakenRoarOutOf@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_KrakenRoarOutOf@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ` |

**Local classes replaced by shared headers.** 0x00924C70 keeps a declaration of its own class, CAIStateGroup_KrakenAttack, for which there is no shared header. All other local classes go:

| Row | Local classes at HEAD that are gone |
|---|---|
| 0x00923CD0 | CCombatActionBase CCreatureAction_KrakenLowAttackInto |
| 0x00923CF0 | CCombatActionBase CCreatureAction_KrakenRiseUp CTCCreatureModeManager CTCKraken |
| 0x00923DA0 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_KrakenRiseUp CIntelligentPointer CTCCreatureModeManager CTCInterface9 CThing CThingAICreature |
| 0x00923E10 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_KrakenReturnToWater CIntelligentPointer CTCCreatureModeManager CTCInterface9 CThing CThingAICreature |
| 0x00923EC0 | CCombatActionBase CCreatureAction_KrakenReturnToWater CTCBoss CTCKraken |
| 0x00923F60 | CCombatActionBase CCreatureAction_KrakenLowAttackOutOf CTCKraken |
| 0x00923FD0 | CCombatActionBase CCreatureAction_KrakenLowAttackLoop CTCKraken |
| 0x00924040 | CCombatActionBase CCreatureAction_KrakenLowAttackLoop CTCKraken |
| 0x009240C0 | CBaseClass CBaseIntelligentPointer CBaseObject CCombatActionBase CCreatureActionBase CCreatureAction_KrakenLowAttackInto CIntelligentPointer CKeyPairCompareLess CTCKraken CThing CThingCreatureBase CVectorMap |
| 0x00924120 | CCombatActionBase CCreatureAction_KrakenLowAttackInto CTCKraken |
| 0x00924180 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_KrakenLowChargeLoop CIntelligentPointer CTCKraken CThing |
| 0x00924200 | CBaseClass CBaseIntelligentPointer CBaseObject CCombatActionBase CCreatureActionBase CCreatureAction_KrakenLowPoseInto CIntelligentPointer CKeyPairCompareLess CTCKraken CThing CThingCreatureBase CVectorMap |
| 0x00924260 | CCombatActionBase CCreatureAction_KrakenHighAttackLoop CTCKraken |
| 0x009242D0 | CCombatActionBase CCreatureAction_KrakenHighAttackLoop CTCKraken |
| 0x00924350 | CBaseClass CBaseIntelligentPointer CBaseObject CCombatActionBase CCreatureActionBase CCreatureAction_KrakenHighAttackInto CIntelligentPointer CKeyPairCompareLess CTCKraken CThing CThingCreatureBase CVectorMap |
| 0x009243B0 | CCombatActionBase CCreatureAction_KrakenHighAttackOutOf CTCKraken |
| 0x00924520 | CBaseIntelligentPointer CCombatActionBase CCreatureActionBase CCreatureAction_KrakenLowAttackLoop CCreatureAction_KrakenLowAttackOutOf CIntelligentPointer CKeyPairCompareLess CKrakenDef CTCKraken CThing CThingCreatureBase CVectorMap allocator pair vector |
| 0x00924670 | CCombatActionBase CCreatureAction_KrakenLowAttackInto CCreatureAction_KrakenLowAttackLoop CCreatureAction_KrakenLowAttackOutOf CThingCreatureBase |
| 0x00924720 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_KrakenLowAttackInto CCreatureAction_KrakenLowAttackOutOf CCreatureAction_KrakenLowChargeLoop CIntelligentPointer CKrakenDef CTCKraken CThing CThingCreatureBase |
| 0x00924880 | CCombatActionBase CCreatureAction_KrakenLowAttackOutOf CCreatureAction_KrakenLowChargeLoop CCreatureAction_KrakenLowPoseInto CThingCreatureBase |
| 0x00924930 | CCreatureAction_KrakenHighAttackLoop CCreatureAction_KrakenHighAttackOutOf |
| 0x00924A90 | CCombatActionBase CCreatureAction_KrakenHighAttackInto CCreatureAction_KrakenHighAttackLoop CCreatureAction_KrakenHighAttackOutOf CThingCreatureBase |
| 0x00924B40 | CCombatActionBase CCreatureActionBase CCreatureAction_KrakenRoarInto CCreatureAction_KrakenRoarLoop CThingCreatureBase |
| 0x00924C70 | CCreatureAction_KrakenHighAttackInto CCreatureAction_KrakenLowPoseInto CCreatureAction_KrakenReturnToWater CCreatureAction_KrakenRiseUp CCreatureAction_KrakenRoarInto CKrakenDef CSoundPair CTCBoss CTCKraken |
| 0x00925330 | CCombatActionBase CCreatureAction_KrakenRiseUp CSoundPair |
| 0x009253C0 | CCombatActionBase CCreatureAction_KrakenReturnToWater CSoundPair |
| 0x00925440 | CCombatActionBase CCreatureAction_KrakenLowPoseInto CSoundPair |
| 0x009254C0 | CCharString CCombatActionBase CCreatureAction_KrakenLowChargeLoop CSoundPair CThingCreatureBase |
| 0x00925560 | CCombatActionBase CCreatureAction_KrakenLowAttackInto CSoundPair |
| 0x009255E0 | CCharString CCombatActionBase CCreatureAction_KrakenLowAttackLoop CSoundPair |
| 0x00925680 | CCombatActionBase CCreatureAction_KrakenLowAttackOutOf CSoundPair |
| 0x00925700 | CCombatActionBase CCreatureAction_KrakenHighAttackInto CSoundPair |
| 0x00925780 | CCharString CCombatActionBase CCreatureAction_KrakenHighAttackLoop CSoundPair |
| 0x00925820 | CCombatActionBase CCreatureAction_KrakenHighAttackOutOf CSoundPair |
| 0x009258A0 | CCombatActionBase CCreatureAction_KrakenRoarInto CSoundPair |
| 0x00925920 | CCombatActionBase CCreatureAction_KrakenRoarLoop CSoundPair |
| 0x009259B0 | CCombatActionBase CCreatureAction_KrakenRoarOutOf CSoundPair |
| 0x00925A70 | CCombatActionBase CCreatureAction_KrakenRiseUp |
| 0x00925A90 | CCombatActionBase CCreatureAction_KrakenReturnToWater |
| 0x00925AB0 | CCombatActionBase CCreatureAction_KrakenLowPoseInto |
| 0x00925AD0 | CCombatActionBase CCreatureAction_KrakenLowChargeLoop |
| 0x00925AF0 | CCombatActionBase CCreatureAction_KrakenLowAttackInto |
| 0x00925B10 | CCombatActionBase CCreatureAction_KrakenLowAttackLoop |
| 0x00925B30 | CCombatActionBase CCreatureAction_KrakenLowAttackOutOf |
| 0x00925B50 | CCombatActionBase CCreatureAction_KrakenHighAttackInto |
| 0x00925B70 | CCombatActionBase CCreatureAction_KrakenHighAttackLoop |
| 0x00925B90 | CCombatActionBase CCreatureAction_KrakenHighAttackOutOf |
| 0x00925BB0 | CCombatActionBase CCreatureAction_KrakenRoarInto |
| 0x00925BD0 | CCombatActionBase CCreatureAction_KrakenRoarLoop |
| 0x00925BF0 | CCombatActionBase CCreatureAction_KrakenRoarOutOf |
| 0x00925C80 | CCombatActionBase CCreatureAction_KrakenRiseUp |
| 0x00925CB0 | CCombatActionBase CCreatureAction_KrakenReturnToWater |
| 0x00925CE0 | CCombatActionBase CCreatureAction_KrakenLowPoseInto |
| 0x00925D10 | CBase_0062f3b0 CCreatureAction_KrakenLowChargeLoop |
| 0x00925D60 | CCombatActionBase CCreatureAction_KrakenLowAttackInto |
| 0x00925D90 | CCombatActionBase CCreatureActionBase CCreatureAction_KrakenLowAttackLoop |
| 0x00925DE0 | CCombatActionBase CCreatureAction_KrakenLowAttackOutOf |
| 0x00925E10 | CCombatActionBase CCreatureAction_KrakenHighAttackInto |
| 0x00925E40 | CCombatActionBase CCreatureActionBase CCreatureAction_KrakenHighAttackLoop |
| 0x00925E90 | CCombatActionBase CCreatureAction_KrakenHighAttackOutOf |
| 0x00925EC0 | CCombatActionBase CCreatureAction_KrakenRoarInto |
| 0x00925EF0 | CBase_0062f3b0 CCreatureAction_KrakenRoarLoop |
| 0x00925F30 | CCombatActionBase CCreatureAction_KrakenRoarOutOf |

**Edited headers.** Both edits stand behind a new switch that is off by default, so no other row changes:

| Header | Switch | What it does | Row |
|---|---|---|---|
| engine/CCreatureAction_KrakenRoar.h | FABLE_RETAIL_KRAKEN_IMPLICIT_COPY | leaves the copy members to the compiler, as in both PDBs, so that Clone has them expanded as in Fable.exe | 0x00923CD0 |
| engine/CTCKraken.h | FABLE_RETAIL_CTCKRAKEN_PHASE_ACCESSORS_INLINE | bodies of the small accessors that Fable.exe has expanded in the actions | 0x00923CD0 |

**Right name against the old home name.** The rows call two constructors of CCombatActionBase by their PDB names, 0x00857F30 `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z` and 0x00858030 `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z`. The home of the first still has an old name, which C_SIG_4 corrects; the second is right at HEAD.

**Taken over from another list.** 0x00925D90 and 0x00925E40 also stood in ED1's draft TABDTOR_2, and six constructors in its list SIG_4. This kit has them now.

**One accessor written out.** In 0x00923CF0 and 0x00923E10 the body of `CThing::GetTC<CTCCreatureModeManager>` stands in the function in place of a call. With the call the compiler also writes the accessor out of line, a copy that nothing uses, and that copy would differ from the home 0x005CC447, which Fable.exe has compiled for size. The own bytes of both functions are equal to Fable.exe's.

**RESIDUAL_OK.tsv.** Step 3b looks for the old names in the landed text by `Class::function`, without the namespace. It has 26 lines, and the only hits are tests of the kit's own rows, which have classes of their own with these names and do not include the row; no landed row outside the kit binds one of the old names. Two of the lines are written by hand in the same form: the constructors 0x009255E0 and 0x00925680 with the PDBs' hash, whose lines for 0x00924520 go (hit: the test of 0x00924670).

**Tests.** No test changes. Every row's test was run with the new text and passes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00924C70, 0x00925330, 0x009253C0, 0x00925440, 0x009254C0, 0x00925560, 0x009255E0, 0x00925680, 0x00925700, 0x00925780, 0x00925820, 0x009258A0, 0x00925920, 0x009259B0, 0x00925C80, 0x00925CB0, 0x00925CE0, 0x00925D10, 0x00925D60, 0x00925D90, 0x00925DE0, 0x00925E10, 0x00925E40, 0x00925E90, 0x00925EC0, 0x00925EF0, 0x00925F30.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00857F30.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0062F3B0: 10 rows; 0x00857F30: 12 rows.
- The home 0x00857F30 keeps its old name until C_SIG_4.
- 0x00924C70 keeps a declaration of its own class, as at HEAD.
- The other tables of the group ACTION are in the C_ACTION kits, C_NYMPH_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 78.
- Behaviour tests (`logs/kit_tests.log`): 78 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 78 rows pass, 0 stop.
- Call targets (step 4c): C_KRAKEN_1: 392 references, 0 BAD, 0 BAD VALUE, 7 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_KRAKEN_1: 78 rows read, 23 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 78 row objects, 0 clashes; 54 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_KRAKEN_1 renamed homes 64 call sites 20 groups to look at 0
- Local classes (`local_models.py`): 78 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 474 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- Full gate, all steps, on this stage, twice, from two root paths (for the names of unnamed namespaces): GATES_PASS on b98ac63f9f (`logs/land_check.log`) and GATES_PASS on ebde88e0d3 (`logs/land_check_path1.log`). The two logs differ in the times of the steps and in nothing else.
- An earlier run of the gate on fa68c02e0c stopped at its size guard: NOHOME_gained.txt had 578 KB, the limit is 400 KB. The gate has grouped the rows of one unit in that list since b98ac63f9f. Neither a check nor the limit was changed, and this kit was not changed.
- **Selection change (step 7d).** 13 homes, 0x00925A70, 0x00925A90, 0x00925AB0, 0x00925AD0, 0x00925AF0, 0x00925B10, 0x00925B30, 0x00925B50, 0x00925B70, 0x00925B90, 0x00925BB0, 0x00925BD0, 0x00925BF0 (all of them deleting destructors) go from strong to pick-any.

## Landing

- Queue subject: land: the thirteen Kraken actions have whole class tables and one source file
- Body: Seventy-eight rows wrote or used the tables of the Kraken's actions, each with its own copy of the class, so that the tables were short or named wrong functions. The classes are private to one source file in the game, so one row now holds that file's functions and the others include it. 53 functions get their PDB names, 10 more the hash of Fable.exe. No function changes.
