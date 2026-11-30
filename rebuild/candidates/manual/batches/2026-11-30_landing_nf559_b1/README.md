# NF559 landing (2026-11-30): twelve slot-named AI / combat rows, CClickable::Initialise, IsGuardOnLevel and the camera mesh-height getter

The hand-back is in `pending/2026-11-30_nf559_handback/`. Rulings NF559-1..4 (with the coordinator's pe.py identity checks) are in
BRIEF_NF_BATCH.md. Batches: `_b1/` (this one), `_b2/`, `_b3/`. 15 rows; agree_pdb 32,545 -> 32,559 (16 moves: 12 rtti_identified and
2 split_fixable to agree_pdb; 0x0055B880 and 0x00661AA0 split_unknown -> split_fixable, their table lines now carrying the PDB
spelling against a stand-in self). Landed with `land_all.sh` against NF558's post rec dump; every stage passed on the first run.

## Runs
- **B1 (12 rows):** slot-named rows onto their engine headers, each taking its PDB self; own `ret N` matches the slot label and the
  NF542-2 tie holds (NF554-1 amended): 0x00921270 / 0x009212C0 (MinionFollowThing Initialise / OnActivate), 0x00928E20 / 0x00929220
  (BanditPlayDice OnReplace / GetDiceGame), 0x009681A0 / 0x009681E0 (TavernKeeper InitCreaturePosition / IsStillValid), 0x008565B0 /
  0x008565D0 (CCombatActionBase GetAnimationIndex / IsKnockdownStrike), 0x00970600 / 0x009705D0 (CreatureUseCoverBase Init /
  Initialise), 0x00977770 / 0x00977A30 (Guildmaster Cleanup / OnDeactivate). No table change.
- **B2 (2 rows):** 0x0055AC90 `NUISystem::CClickable::Initialise` onto NUISystem_CClickable.h (edited test), binding its base call
  0x0055B880 as `?Initialise@CHoverable@NUISystem@@UAEXXZ` (FableWin only: one PDB; FableWin twin 0x022B9990); 0x00958C00
  IsGuardOnLevel narrows 3 -> 2 spellings (F559-9 closes it).
- **B3 (1 row):** 0x0084D8B0 `NCameraModes::CBase::GetObservedThingCurrentMeshHeight`, binding 0x00661AA0 as
  `?GetCurrentMeshHeight@CThingCreatureBase@@QBEMXZ` (Ego_r + FableWin; Ego_r twin 0x00845420). Strict reads WORSE only because HEAD
  stops at HEADER_POLICY; non-strict warns 3 -> 1 (NF559-2).

## Held at hand-back
0x00BD27F0 / 0x00BA6EF0 / 0x0071DE20 (NF559-1: NF532-4 governs), 0x0057AE53 (F559-3), 0x00724240 (F559-4, NF561), 0x009A6610
(F559-5); 0x00A6AAA0 is header lane (F559-6). See HOLDS.tsv.
