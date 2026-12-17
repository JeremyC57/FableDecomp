# Agent C PAUSE_STATE (PLAN5 round 11, 2026-12-17) -- paused by owner before any build

## State
- Round 11 made no kits, no worktree, no builds; no cl.exe started. Round-10 note is PAUSE_STATE_round10.md.
- At pause (22:30 UTC) P5C_HS_1 was not yet in $S/landq.done (queue on P4B_R23B, HS_1 next). Base wt_p4c11 on
  origin/FullDecomp only once HS_1 is listed (its header adds the SELFSTATS opt-in the next kit builds on).

## Planned kit P5C_HS_2 (class:CTCHeroStats rest; needs >= 5 moves) -- survey done, nothing edited
Read at FETCH_HEAD 52f9079ee4. PDB spellings checked in egor/fablewin_pdb_names (both sets agree for every one below).
1. 0057aad9 GetPercentageThroughRenownLevel (QBEMXZ) / 0057ab6a GetMaxBoastingCrowdForRenownLevel (QBEJJ@Z): self ports.
   Add an opt-in to engine/CHeroStatsDef.h (e.g. FABLE_RETAIL_CHEROSTATSDEF_RENOWNLEVELS) typing RenownLevelCosts +0xac and
   RenownLevelMaxBoastingCrowd +0xc4 as std::vector<long> (include stlport/fable_containers.h, as HUD_STAMINA_PASS30 does).
   Read the def raw (CGAMEDEFINITIONMANAGER_HEROSTATSDEF PHeroStatsDef), not through CDefPointer-> (adds `add eax,0DCh`).
   0057ab6a: stack arg unused (`ret 4`), level = RenownLevel member; three separate size() evaluations.
2. B3 binder 008995d0 (SetHeroAsTeenager): local stand-ins SetAge_0057b26f / ResetTrainingStatus_0057a5be -> the header's
   ForceStaminaTo(float) (STAMINA opt-in) and SoberUp() (STAMINA + BED_GLOBAL_UPDATE_PASS29). Moves 0057b26f.
3. B6d 0057a5be SoberUp: self is a free __fastcall CTCHeroStats_SoberUp stand-in (writes +0x1ac=-1, +0x19c=0, +0x1b8=1,
   +0x1a0=0); port onto the header (map offsets to PDB members), self ?SoberUp@CTCHeroStats@@QAEXXZ. With (2) moves 0057a5be.
4. B3 0057c999 SetMoneyAsConfiscated: binders 008986d0 / 00898940 use `struct HeroStatsMethods:CTCHeroStats` -> call
   CTCHeroStats::SetMoneyAsConfiscated directly (declare it in the header via an add-only opt-in if absent). Record flag t3.
5. B6a 0057a6b8 GetMoralityCategory: enum EMoralityCategory -> EMorality (?GetMoralityCategory@CTCHeroStats@@QBE?AW4EMorality@@XZ);
   binder 0057be71 spells QAEJXZ, fix it too. Flag t3.
6. B6a 0057bc6e SetMarriageState: header MARRIAGE opt-in already declares the private const-pointer form (friend CTCWife);
   port self onto it; binder 006d0180 spells ?SetMarriageState@CTCHeroStats@@QAEXPAVCThing@@J@Z -> fix. Flag t3.
7. B6a 0057bb8d AddNewMarriage: private (PBVCThingAICreature, PBVCThingBuilding, EMarriageState), header CTCWIFE_MARRY opt-in
   declares it; GetSex is ?GetSex@CThingCreatureBase@@QBE?AW4ESex@@XZ (const). Caller 006d18a0 already spells it.
8. Lower priority: 0057ae53 GetWivesInMarriageState (needs list<const CThingAICreature*> clear 0057f5e1 / push_back 005805c9
   spelled as std members; header WIVES opt-in declares it), 0057adb8 (GetSubDef<CHeroDef>), 0057adf7 / 0057cb4b
   (HousePositions +0x160), 0057b3e2 (PeekTC).
Workflow: copy hs/ scripts (build.sh, cc.sh, port.py, rb.py) to a new hs2/ and repoint W to wt_p4c11; DECISIONS.tsv +
decisions_check.py before editing; gate via $S/gate_slot.sh.

## After CTCHeroStats
Brief order: CUserProfileManager, CBankFile, CThing, CPlayerGui, CTCVillage, CTCInventoryItem, CAIStateGroupBase, CTCInventory,
CWorld, CPlayer (refilter against fresh OPEN.tsv; one header per kit, >= 5 moves). 0x00BFD290 / 0x008E0780 ride their units.
Not ours: 0085f0c0. NCreatureMode ??_G ctor-port rows stay LEFT.
Lessons: see PAUSE_STATE_round10.md.
