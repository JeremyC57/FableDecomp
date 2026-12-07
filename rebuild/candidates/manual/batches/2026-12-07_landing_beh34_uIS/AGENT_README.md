# runs/uIS (agent BEH34, 2026-12-07): 0x006621A0 stand-in self -> ?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ -- READY (stands on HEAD alone; T3PORT=006621a0:nf296)

| address | change | grade |
|---|---|---|
| 0x006621A0 | self `?M@S@@QAEDXZ` (padded local structs; catalog CPersistContext_TransferableSubComponent<CCreatureStatsDef>::AreDefaultValsApplied, propagated) -> `?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ` (Ego_r 0x0053D020 + FableWin 0x01D9D1D0): `return PDef->AbleToStrafe;` on CThingCreatureBase.h (the existing `FABLE_RETAIL_GROUP_ACTION_FACING` declaration) + CThingCreatureDef.h (`_MEMBERS`, flag block +0x148), the landed GetDefHoverSlowSpeed 0x006620E0 form | MATCH PASS strict headers + strict leaf (new test, PassPattern `006621a0_TEST PASS`) |

Identity (beyond the two name sets): Ego_r order MakeNoise / GetEyeGraphic / GetCombatType / GetDamageMultiplier / GetDamageMeleeUnarmed / IsAbleToStrafe /
IsFreeToFinishAction / IsFreeToPerformAction = retail 0x00662110 / 0x00662160 / 0x00662170 / 0x00662180 / 0x00662190 / 0x006621A0 / 0x006621C0 / 0x00662210
(MakeNoise, GetEyeGraphic landed under those selves); the body reads CThingCreatureDef's second flag bit (Ego_r +336 less 8 = 0x148: LeaveDeadCreature,
AbleToStrafe, ...). fold_list.tsv has no entry for the address; no absolute reference in retail.
Binders (16 rel32 sites in 11 rows; read from each row's declaration of the callee: class + qualifiers, not from compiled objects): 0x0093D180, 0x0093E240, 0x0093E2D0, 0x00955620, 0x00962D50, 0x00963A50, 0x0096EDB0, 0x00972110,
0x0097E140 emit the PDB spelling; **0x0093E5E0 and 0x0096EE90 still emit the made-up `?IsInCombatMode@CThing@@QAE_NXZ`** (row-local CThing; no table line
since uMC deleted it, so the tracker does not see it). Moving them is a port (ruling 2), T3 nf296 line 349; not done here (NAME_FIXES lead).
Headers: none changed. Checks: pk EQ=0 NEQ=0 NOADDR=2; GATE2 OK; XCHECK OK; land_check pre (no-claim, `T3PORT=006621a0:nf296`) PASS.
T3: line 334 (nf296, identity research of this body) is closed by this run (T3_PORTED.tsv); line 349 (unit 4, the two binders) stays open: the T3PORT skip
covers both nf296 lines, so the lander needs it as an acknowledgement for 349 (RULINGS_NEEDED).
Tables: none. relabel.tsv -> CThingCreatureBase IsAbleToStrafe. EXPECTED_MOVES (trksim2): 0x006621A0 split_fixable -> agree_pdb.
