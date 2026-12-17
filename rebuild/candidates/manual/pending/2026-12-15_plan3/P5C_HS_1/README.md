# P5C_HS_1: twelve CTCHeroStats self rows move off their CTCHeroStats_Retail stand-ins onto engine/CTCHeroStats.h, and HasMarriageInState takes its private PDB spelling, 15 rows, 12 tracker moves

Agent C, PLAN5 round 10, unit class:CTCHeroStats (first kit of the unit). Kit input `logs/HS1.tsv`; source edits `logs/edits.patch`;
respell_batch prep / build --headers.

**Self ports (B6b, 11).** 0x0057A730 SetMaxStamina, 0x0057A774 SetMoney, 0x0057A82A Drink, 0x0057A8AF GetHeroStatExperience,
0x0057A90B GetMaxExtraMaxHealth, 0x0057A962 GetMaxExtraMaxStamina, 0x0057AA5B GetFavouriteAbility, 0x0057AAA8 GetNumberOfAbilityCasts,
0x0057AC4B HasCurrentMarriage, 0x0057ACC4 GetHeroSexuality, 0x0057AD1D GetNumberOfCurrentSpouses each defined a row-local
`CTCHeroStats_Retail` stand-in with padding. Each now includes engine/CTCHeroStats.h (retail SERIALISE branch: the typed layout with
std::vector / std::list<CHeroMarriageInfo>) and defines the PDB member with the PDB signature: HasCurrentMarriage returns bool (`QBE_NXZ`),
GetHeroSexuality returns EHeroSexuality, GetNumberOfCurrentSpouses is const, GetHeroStatExperience takes EHeroExperienceStatCategory.
The def-reading rows use engine/CGameDefinitionManager.h: Drink reads the raw HEROSTATSDEF pointer (the operator-> of a def-pointer object
materialises `add eax,0DCh`), GetMaxExtraMaxHealth / GetMaxExtraMaxStamina take the counted CDefPointer copy (DEFPOINTERS + HUD_STAMINA_PASS30,
as the landed 0x0057A939). Every leaf equals the retail oracle bytes (relocations zeroed); the build proves each by leafeq.
The three std::list rows place `#pragma optimize("s", on)` after the includes, so the STLport iterator inlines they emit (`_M_incr` etc.)
are compiled as in their homes (0x0041C7A0 `_M_incr` IDENTICAL); with the pragma first the pk_all step found a NEQ pick-any copy.

**HasMarriageInState (C7, 0x0057AC29).** Ego_r.pdb (release tc_hero_stats.obj, 0x0056E00C) and FableWin.pdb (0x01E6D5A0) both spell it
private: `?HasMarriageInState@CTCHeroStats@@ABE_NW4EMarriageState@@@Z`. The assign line's target (QBE, read off binder 0x00897B70) was the
binder's own guess. The self row is ported onto the header (leaf EQ); its callers follow: 0x0057AC4B (above) and the script binders
0x00897B70 GetHeroHasDivorcedMarriage, 0x00897BD0 GetHeroHasChildren, 0x00897C30 GetHeroHasMurderedWife, whose local CTCHeroStats models
now declare it private with `friend class CGameScriptInterface` (leaves EQ, 92 bytes each; only the callee spelling changes).

**Header (add-only).** engine/CTCHeroStats.h gains `FABLE_RETAIL_CTCHEROSTATS_SELFSTATS` (declarations of SetMaxStamina, SetMoney,
GetMaxBoastingCrowdForRenownLevel, HasCurrentMarriage, ResetTrainingStatus and the private HasMarriageInState, plus a forward
`enum EMarriageState`). No includer defines it, so no other row preprocesses differently.

**Tests.** The rows' tests are self-contained behaviour mirrors (no include of the row); unchanged.

**DECISIONS.tsv (12, PDB, empty basis):** decisions_check `--pending --rows` passes all 12.

**Moves (12).** 11 B6b selves split_fixable -> agree_pdb; 0x0057AC29 split_unknown -> agree_pdb.

**LEFT (rest of the unit).**
- 0x0057AAD9 GetPercentageThroughRenownLevel / 0x0057AB6A GetMaxBoastingCrowdForRenownLevel: need CHeroStatsDef RenownLevelCosts /
  RenownLevelMaxBoastingCrowd typed as std::vector<long> (an opt-in in engine/CHeroStatsDef.h); not done this kit.
- 0x0057ADB8 ResetTrainingStatus: its stand-in defines a GetSubDef<CHeroDef> stand-in with a FindDef stand-in callee; needs the real
  CDefClassBase::GetSubDef template.
- 0x0057B3E2 GetNumberOfAvailableAbilities (PeekTC), 0x0057ADF7 / 0x0057CB4B Remove/AddHousePosition (HousePositions untyped in the header).
- B3 0x0057B26F / 0x0057C999, B6d 0x0057A5BE, B6a 0x0057A6B8 / 0x0057AE53 / 0x0057BB8D / 0x0057BC6E.

- Queue subject: `land: P5C_HS_1, twelve CTCHeroStats self rows move off their CTCHeroStats_Retail stand-ins onto engine/CTCHeroStats.h and HasMarriageInState takes its private PDB spelling, 15 rows, 12 tracker moves`
- Body: `PLAN5 lane C round 10, unit class:CTCHeroStats. Eleven B6b self rows (SetMaxStamina .. GetNumberOfCurrentSpouses) and C7 0x0057AC29 HasMarriageInState define the PDB members on engine/CTCHeroStats.h (SERIALISE branch, new add-only SELFSTATS opt-in) instead of a padded CTCHeroStats_Retail stand-in; every leaf equals retail. HasMarriageInState is private in Ego_r and FableWin (ABE), so its callers 0x0057AC4B, 0x00897B70, 0x00897BD0 and 0x00897C30 take that spelling (the script binders declare it private with friend CGameScriptInterface). Moves: 12 to agree_pdb.`
