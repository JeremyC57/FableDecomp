# Kit P2_HS_2: the rest of CTCHeroStats takes its PDB spellings (renown tables, SoberUp, morality category, marriage, confiscation), 11 rows, 8 tracker moves

Producer P2 (PLAN6, lane C units), queue line 1: the resumed PLAN5 kit P5C_HS_2 (surveyed in round 11, built and gated here under the P2_ prefix).
Built at a512bf659f with `respell_batch.py prep` / `build --headers --hand` (11 rows proven, 0 left, tracker check matches 8 moves). Gated at a512bf659f: `KIT_P2_HS_2_GATES_PASS`, 175 s (`logs/gate_P2_HS_2.log`).

- **Renown tables (0x0057AAD9, 0x0057AB6A).** The self rows move off their `CTCHeroStats_Retail` stand-ins (and the local `CLongVector` /
  padded `CHeroStatsDef`) onto engine/CTCHeroStats.h (SERIALISE; PERSONALITY for GetPercentageThroughRenownLevel, SELFSTATS for
  GetMaxBoastingCrowdForRenownLevel) and engine/CHeroStatsDef.h, which gets an add-only opt-in `FABLE_RETAIL_CHEROSTATSDEF_RENOWNLEVELS`
  typing RenownLevelCosts (+0xAC) and RenownLevelMaxBoastingCrowd (+0xC4) as `std::vector<long>` (Ego_r.pdb types; no layout change). The
  definition is read through the raw `PHeroStatsDef` word (CGAMEDEFINITIONMANAGER_HEROSTATSDEF), as retail does. Leaf EQ; the STLport
  vector copies the TU now emits read pk_all NOADDR / EQ (0x0040F220), no NEQ.
- **SoberUp (0x0057A5BE).** The free `__fastcall CTCHeroStats_SoberUp(CTCHeroStats*)` stand-in becomes `CTCHeroStats::SoberUp()` on the
  header (SERIALISE + STAMINA + BED_GLOBAL_UPDATE_PASS29 declare it): FrameToVomit / Drunkenness / UpdateDrunkenness / BeerReservoir, the
  stores in retail order. Leaf EQ.
- **SetHeroAsTeenager binder (0x008995D0).** Its local `CTCHeroStats` with the guessed `SetAge_0057b26f` / `ResetTrainingStatus_0057a5be`
  goes; the row includes the header (STAMINA + BED_GLOBAL_UPDATE_PASS29) and calls `ForceStaminaTo(1.0f)` (0x0057B26F) and `SoberUp()`
  (0x0057A5BE). Object-equal (objeq_rename). Moves 0x0057B26F and, with the self, 0x0057A5BE.
- **SetMoneyAsConfiscated binders (0x008986D0, 0x00898940).** The local `struct HeroStatsMethods : CTCHeroStats` stand-in goes; the call is
  `CTCHeroStats::SetMoneyAsConfiscated(bool)` (0x0057C999, the self already spells it). New add-only opt-in
  `FABLE_RETAIL_CTCHEROSTATS_CONFISCATE` declares it in both branches of the header (these binders include the generated model without
  FABLE_RETAIL_CTCHEROSTATS). Leafeq with the callee pair. 0x00898840 declares the same stand-in but never calls it: left untouched.
- **GetMoralityCategory (0x0057A6B8, binder 0x0057BE71).** The self moves onto the header with a new add-only opt-in
  `FABLE_RETAIL_CTCHEROSTATS_MORALITYCATEGORY` (forward enum EMorality, `QBE?AW4EMorality@@XZ`, as the caller 0x0089A000 spells it; was a
  local class with an `EMoralityCategory` stand-in enum). CheckForNewExpressions (0x0057BE71) respells its `long GetMoralityCategory()`
  (QAEJXZ) declaration; its `// Leaf:` line now carries the full mangled name (the HEAD row read LEAF_MISMATCH under the strict regrade).
- **Marriage (0x0057BC6E, binder 0x006D0180; 0x0057BB8D).** SetMarriageState and AddNewMarriage take the private, const-pointer PDB forms
  (`AAE ... PBVCThingAICreature`, friend CTCWife, as the header's MARRIAGE / CTCWIFE_MARRY opt-ins declare them). CTCWife::Divorce respells its
  `(CThing*, long)` declaration. AddNewMarriage reaches the wife and home through their bases (forward-declared CThingAICreature /
  CThingBuilding, no new local models) and calls the const Ego_r.pdb `?GetSex@CThingCreatureBase@@QBE?AW4ESex@@XZ` (HAND.tsv line; the
  stand-in binding `?GetSex@CThingCreatureBase@@QAEJXZ` at 0x00661FF0 is deleted). These three rows keep their HEAD local CTCHeroStats models
  (HDR_AS_HEAD); a full header port is left to a later kit.
- **Tables.** TABLE_CHANGES.tsv: 6 stand-in spelling deletes (GetMoralityCategory QAEJXZ, GetSex QAEJXZ, ResetTrainingStatus_0057a5be,
  SetAge_0057b26f, SetMarriageState `(CThing*, long)`, HeroStatsMethods::SetMoneyAsConfiscated) and 1 add. self_symbols: 6 self respells.
- **Headers.** engine/CTCHeroStats.h (CONFISCATE in both branches, MORALITYCATEGORY) and engine/CHeroStatsDef.h (RENOWNLEVELS): guarded,
  add-only; 286 includers checked, the 5 that preprocess differently are kit rows.
- **Step 4 (pl_regrade.py, strict) on all 11 rows before the build: RELOCATION_MATCH / MATCH + PASS.**

**Addresses taken.** 0057aad9 0057ab6a 0057a5be 0057b26f 0057c999 0057a6b8 0057bc6e 0057bb8d (lane C / P2; reserved.py free), binders 008995d0
008986d0 00898940 0057be71 006d0180 (free). Left for later CTCHeroStats kits: 0057adb8 (GetSubDef<CHeroDef>), 0057b3e2, 0057adf7 / 0057cb4b
(HousePositions), 0057ae53 (WIVES list).

**Moves (8).** 0057a5be, 0057a6b8, 0057aad9, 0057ab6a, 0057b26f, 0057bb8d, 0057bc6e, 0057c999: split_fixable -> agree_pdb.

## Landing
- Queue subject: `land: P2_HS_2, the rest of CTCHeroStats takes its PDB spellings - renown tables on a typed CHeroStatsDef, SoberUp, GetMoralityCategory, the private marriage members and SetMoneyAsConfiscated, 11 rows, 8 tracker moves (PLAN6 kit P2_HS_2)`
- Body: `GetPercentageThroughRenownLevel and GetMaxBoastingCrowdForRenownLevel move onto engine/CTCHeroStats.h with CHeroStatsDef's renown tables typed as std::vector<long> (new RENOWNLEVELS opt-in); SoberUp leaves its free __fastcall stand-in for the header member; SetHeroAsTeenager calls ForceStaminaTo and SoberUp instead of two guessed names; the confiscation binders call CTCHeroStats::SetMoneyAsConfiscated (new CONFISCATE opt-in); GetMoralityCategory returns EMorality (new MORALITYCATEGORY opt-in) and CheckForNewExpressions respells its call; SetMarriageState and AddNewMarriage take their private const-pointer PDB forms, with CTCWife::Divorce and the const GetSex callee respelt. Six stand-in bindings are deleted. Resumed PLAN5 kit P5C_HS_2. Built at a512bf659f: 8 moves to agree_pdb.`
