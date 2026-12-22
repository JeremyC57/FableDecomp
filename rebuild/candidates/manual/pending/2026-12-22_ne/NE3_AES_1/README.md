# NE3_AES_1: 17 script classes: CreateActiveEntityScript and the deleting destructor of CActiveEntityScript<T> take their PDB names

34 rows (17 pairs), 51 tracker moves: 51 standin -> agree_pdb.

**Problem.** Each CreateActiveEntityScript row modelled five classes in a namespace of its own, so it bound private spellings of the class table, 0x00CE1110 and 0x00CE10B0. Each deleting destructor row
was a hand-written free function under one shared stand-in name.

**Names.** From the reviewed list NR5 (FAMILY_ActiveEntityScript.tsv), one rule for all:
- The CreateActiveEntityScript row stores the class table of CActiveEntityScript<T>; slot 4 of that table is the landed SuspendableProcess of T. All 17 names are in Ego_r.pdb and in FableWin.pdb.
- The deleting destructor is slot 0 of the same table, which no other code stores. It is compiler-generated, so the row is a thin row that includes its owner, as the 86 landed siblings are.
- 0x00CE0EF0 differs from its siblings in one point: ~CCountedPointer is only declared there; with a visible body VC7.1 exchanges two frame slots.
- CQ_HeroSoulsMotherScript has no shared header yet; its owner row declares it as `class X : public CLevelScriptBase<CQ_SunnyvaleMasterData> { };`.

**Edit.** No header changes. The owners use the shared headers; the thin rows hold comments and one include.

**Compiler flag.** All 34 rows get /d2inlS20 with FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY, the form of docs/pipeline/INLINE_DEPTH_REVISIT.md for the landed pairs; the flags are in CATALOG_EDITS.tsv.
- logs/flags_leaf_check.log: HEAD's object at HEAD's flags against the new object at the new flags, own function equal for all 34 rows. The numbers are from the fixed checker (2026-12-22 03:13 UTC), which compiles a thin row with this kit's text of its host; the earlier one used HEAD's.
- logs/no_flag_check.log: without the flag every ??_G is 30 bytes instead of 48. The owners' own functions are equal without it too. They need the flag because the same unit emits the ??_G that the
  thin row takes; without it the owner would add a differing copy of ??_G.
- The kit was built through $S/gen4/tools/rb_ne2.py, which gives respell_batch the new flags for the new objects only; HEAD's objects are compiled at HEAD's flags.

**Class tables.** The script classes have no RTTI, so gate step 6 finds no table for them. Each table was read against the one that the class's constructor stores (logs/vtnortti_<address>.txt): all 7 slots of CActiveEntityScript<T> and both slots of CEntityScriptBinding<T> agree in all 34 rows. A deleting destructor row does not store its table itself; its log names the constructor row of this kit that does. VT_ACCEPT.tsv has one line per row, with the expected verdict in logs/vt_<address>.expected.

**Tests.** Unchanged.

| owner | deleting destructor | T (NScript::) | class table |
|---|---|---|---|
| 0x00CE0EF0 | 0x00CE1250 | CPersonalScript_GlobalThingsScript | 012c3578 |
| 0x00D7C2E0 | 0x00D7C440 | CQ_HeroSoulsThunderScript | 012d3978 |
| 0x00D7FAB0 | 0x00D7FC10 | CQ_HeroSoulsArenaScript | 012d3fe0 |
| 0x00D82210 | 0x00D82370 | CQ_HeroSoulsBriarScript | 012d4428 |
| 0x00D844A0 | 0x00D84600 | CQ_HeroSoulsMotherScript | 012d47c0 |
| 0x00D89580 | 0x00D896E0 | CQ_HeroSoulsNostroScript | 012d4f84 |
| 0x00D8A960 | 0x00D8AAE0 | CQ_HerosOldHouseScript | 012d5114 |
| 0x00D915B0 | 0x00D91710 | CQ_HobbeCaveScript | 012d5b70 |
| 0x00D9D930 | 0x00D9DAC0 | CQ_HobbeToothContestScript | 012d6c44 |
| 0x00D9FFD0 | 0x00DA0130 | CQ_MinionCampScript | 012d6e5c |
| 0x00DA8320 | 0x00DA84B0 | CQ_MinionClifftopChaseScript | 012d7844 |
| 0x00DB8520 | 0x00DB8680 | CQ_NewOakValeIntroScript | 012d95b0 |
| 0x00DC0170 | 0x00DC02D0 | CQ_OakValeBanditRaidScript | 012d9f9c |
| 0x00DC8700 | 0x00DC8860 | CQ_OpeningGraveyardSecretPassageScript | 012daa38 |
| 0x00DCF790 | 0x00DCF8F0 | CQ_OrchardFarmRaidScript | 012db50c |
| 0x00DD9300 | 0x00DD9460 | CQ_PrisonEscapeRescueMotherScript | 012dc584 |
| 0x00DDC7D0 | 0x00DDC950 | CQ_PrisonRaceScript | 012dca80 |

**One PDB.** Each deleting destructor name is in one PDB name set; the other lists the vector form ??_E of the same destructor.

| address | T | name set |
|---|---|---|
| 0x00CE1250 | CPersonalScript_GlobalThingsScript | Ego_d.pdb |
| 0x00D7C440 | CQ_HeroSoulsThunderScript | FableWin.pdb |
| 0x00D7FC10 | CQ_HeroSoulsArenaScript | FableWin.pdb |
| 0x00D82370 | CQ_HeroSoulsBriarScript | FableWin.pdb |
| 0x00D84600 | CQ_HeroSoulsMotherScript | FableWin.pdb |
| 0x00D896E0 | CQ_HeroSoulsNostroScript | Ego_d.pdb |
| 0x00D8AAE0 | CQ_HerosOldHouseScript | FableWin.pdb |
| 0x00D91710 | CQ_HobbeCaveScript | Ego_d.pdb |
| 0x00D9DAC0 | CQ_HobbeToothContestScript | Ego_d.pdb |
| 0x00DA0130 | CQ_MinionCampScript | FableWin.pdb |
| 0x00DA84B0 | CQ_MinionClifftopChaseScript | Ego_d.pdb |
| 0x00DB8680 | CQ_NewOakValeIntroScript | Ego_d.pdb |
| 0x00DC02D0 | CQ_OakValeBanditRaidScript | Ego_d.pdb |
| 0x00DC8860 | CQ_OpeningGraveyardSecretPassageScript | Ego_d.pdb |
| 0x00DCF8F0 | CQ_OrchardFarmRaidScript | Ego_d.pdb |
| 0x00DD9460 | CQ_PrisonEscapeRescueMotherScript | Ego_d.pdb |
| 0x00DDC950 | CQ_PrisonRaceScript | FableWin.pdb |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 34 rows, none new.

**Definers.** The 34 new selves were compared with every landed object that defines one of them (gate step 3d's definer census over all landed objects, before the build): no landed object holds a copy, so step 6b has nothing to stop on.

## Landing
- Queue subject: `land: 17 script classes take the PDB names of CreateActiveEntityScript and of the CActiveEntityScript deleting destructor, 51 tracker moves (kit NE3_AES_1)`
- Body: `The owners move from row-local models to the shared script headers and take the exact Ego_r.pdb / FableWin.pdb names; the deleting destructors become thin rows of them, as the 86 landed siblings. All 34 rows carry /d2inlS20.`
