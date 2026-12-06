# runs/rsBD (agent BEH17, PRIORITY beh17): 0x004CC000 CTCBattleCharge::SetThingCollisionPtr onto engine/CTCBattleCharge.h
- Header (HEADERS/engine/CTCBattleCharge.h, BEH16 HEADER_REQUESTS 2 granted in the rsM README): add-only opt-in
  `FABLE_RETAIL_CTCBATTLECHARGE_SETTHINGCOLLISIONPTR` (public, after the accessors): `void SetThingCollisionPtr(CThing* thing);`
  (FableWin.pdb ?SetThingCollisionPtr@CTCBattleCharge@@QAEXPAVCThing@@@Z, one PDB set, used as proven). No layout change.
- Row: the local `#pragma pack` CTCBattleCharge model is gone; the row defines FABLE_RETAIL_CTCBASE, _CTCBATTLECHARGE_STARTUP_PASS24,
  _CTCBATTLECHARGE_CREATEHIT_PASS27 (CollidedThing +0x24, Ego_r.pdb +36) and the new macro, and includes engine/CTCBattleCharge.h.
- Grade (logs/vland_new.log): RELOCATION_MATCH PASS, strict headers + strict leaf (HEAD needed non-strict). Object byte-identical to
  HEAD's (comdatcmp 7 / 7). pk_all EQ 2 NEQ 0 NOADDR 3 (as rsBC); vtgate2 ??_7?$CIntelligentPointer@VCThing@@@@6B@ retail 0x01238C6C
  1 slot OK, ??_G bytes EQ, GATE2 OK.
- hdrcheck2: `CHANGED engine/CTCBattleCharge.h default=same[333]`, every pre-existing macro =same, the new macro DIFF[333]. Includer proof
  83 SAME / 0 DIFF (shared with rsI). The new macro is defined nowhere in the tree.
- The landed file keeps the old name CTCCollisionHandler0xA8_OnThingCollision_004cc000.cpp (BEH16 noted it should become
  CTCBattleCharge_SetThingCollisionPtr_004cc000.cpp; coordinator's call). No name / table / tracker change.
- land_check pre: claim-only FAIL; no-claim PASS (logs/).
