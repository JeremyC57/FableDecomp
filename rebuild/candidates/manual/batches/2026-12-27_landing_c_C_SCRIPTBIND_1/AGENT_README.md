# C_SCRIPTBIND_1: the class table of the entity script binding in 46 script `Main` rows has both of its functions

Account C kit, made on C's second machine, from the list of wrong class tables (group SCRIPT, 2026-12-27). 46 rows, no header, no home, no name, no compiler flag changes. Built with `respell_batch.py prep / build` at 90d2c5a245, gated at 215e173393. The function bodies of the 46 rows do not change: only the declarations above them. 44 of the 46 tests are new and run the row's own function; two stay models (section 4).

**On top: what needs reading**

- **One cure for all 46 tables.** Each row had its own copy of the template `CEntityScriptBinding<T>` with one virtual function, `GetEntityScriptName`. Fable.exe's table has two; the second is `CreateActiveEntityScript`. The rows include the shared `engine/CEntityScriptBinding.h` now, which has both, in the order of Fable.exe. The local template and its local base are gone.
- **Four rows** (0x00CF0790, 0x00D89E60, 0x00DBF2D0, 0x00DDDE20) forced their local constructor inline. They set the landed switch `FABLE_RETAIL_CENTITYSCRIPTBINDING_FORCEINLINE_CTOR` of the shared header instead.
- **25 rows also lose a wrong copy that is in use.** Their copy of `~CSpawnedFuncBase` had the predicate pointer's destructor expanded (76 bytes); Fable.exe's function 0x00CDD4C0 calls it. The landed switch `FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY` makes the copy equal.

## 1. What changes, and why

**Problem.** VC7.1 marks a class table as pick-any: a link may take the table of any object that has it. A table from one of these 46 rows ends after the first function, so a script that creates an entity through it would call whatever stands behind it.

**Class tables**

| Table | Script class `T` | Row | Slot 0 | Slot 1 (was missing) |
|---|---|---|---|---|
| 0x012C6130 | `CQ_ArenaHoldingScriptScript` | 0x00CF0790 | 0x00CF0B50 | 0x00CF66E0 |
| 0x012C850C | `CQ_BanditCampScript` | 0x00D00AF0 | 0x00D014B0 | 0x00D03160 |
| 0x012CB760 | `CQ_DragonBossFightScript` | 0x00D255E0 | 0x00D257C0 | 0x00D26000 |
| 0x012CC6A0 | `CQ_EndGameBossBattleScript` | 0x00D2F7F0 | 0x00D2FA30 | 0x00D2FEA0 |
| 0x012D0304 | `CQ_GuildTrainingMeleeScript` | 0x00D55E90 | 0x00D565B0 | 0x00D58300 |
| 0x012D16A8 | `CQ_GuildTrainingWoodsDepartureScript` | 0x00D61D20 | 0x00D62260 | 0x00D64210 |
| 0x012D1D4C | `CQ_GuildTrainingWoodsMeleeScript` | 0x00D66620 | 0x00D66870 | 0x00D670E0 |
| 0x012D42E4 | `CQ_HeroSoulsBriarScript` | 0x00D80E40 | 0x00D81620 | 0x00D82210 |
| 0x012D4758 | `CQ_HeroSoulsMotherScript` | 0x00D835D0 | 0x00D83CE0 | 0x00D844A0 |
| 0x012D4E68 | `CQ_HeroSoulsNostroScript` | 0x00D87CB0 | 0x00D88250 | 0x00D89580 |
| 0x012D5074 | `CQ_HerosOldHouseScript` | 0x00D89E60 | 0x00D8A230 | 0x00D8A960 |
| 0x012D6D04 | `CQ_MinionCampScript` | 0x00D9E5E0 | 0x00D9E8A0 | 0x00D9FFD0 |
| 0x012D9EC0 | `CQ_OakValeBanditRaidScript` | 0x00DBF2D0 | 0x00DBF9D0 | 0x00DC0170 |
| 0x012DB2BC | `CQ_OrchardFarmRaidScript` | 0x00DCC770 | 0x00DCD0D0 | 0x00DCF790 |
| 0x012DCBC4 | `CQ_PrisonWardenGameScript` | 0x00DDDE20 | 0x00DDE220 | 0x00DDEEE0 |
| 0x012DE194 | `CQ_SummoningTheShipScript` | 0x00DF13A0 | 0x00DF16A0 | 0x00DF3550 |
| 0x012DE578 | `CQ_TentacleKrakenBossFightScript` | 0x00DF4240 | 0x00DF4510 | 0x00DF4A50 |
| 0x012E01F8 | `CQ_WaspBossScript` | 0x00E0EA40 | 0x00E0F1C0 | 0x00E12170 |
| 0x012E0FCC | `CQ_WizardBattleScript` | 0x00E1A990 | 0x00E1AE40 | 0x00E1BF60 |
| 0x012E1504 | `CQR_EscortTraderScript` | 0x00E1E110 | 0x00E1E520 | 0x00E1F620 |
| 0x012E2090 | `CQS_GuardianTrophyDealerInfoScript` | 0x00E27920 | 0x00E27AB0 | 0x00E27CB0 |
| 0x012E2214 | `CQS_MeetSisterScript` | 0x00E28DE0 | 0x00E28F60 | 0x00E29110 |
| 0x012E5F2C | `CV_BookCollectingScript` | 0x00E54450 | 0x00E54570 | 0x00E546D0 |
| 0x012E7004 | `CV_BodyGuardScript` | 0x00E5D4F0 | 0x00E5D8F0 | 0x00E5F000 |
| 0x012E73C8 | `CV_ChickenKickingScript` | 0x00E62A00 | 0x00E62D50 | 0x00E64020 |
| 0x012E97DC | `CV_ExposeMayorScript` | 0x00E75BA0 | 0x00E76350 | 0x00E774E0 |
| 0x012EA57C | `CV_FishingCompetitionScript` | 0x00E7E370 | 0x00E7E560 | 0x00E7ED60 |
| 0x012EAFEC | `CV_FisticuffsClubScript` | 0x00E82220 | 0x00E824D0 | 0x00E83BC0 |
| 0x012EBAF8 | `CV_GhostGrannyNecklaceScript` | 0x00E8B9C0 | 0x00E8BD20 | 0x00E8D0E0 |
| 0x012ECEAC | `CV_HeroDollsScript` | 0x00E96F10 | 0x00E96FA0 | 0x00E98460 |
| 0x012ED5F4 | `CV_IntroductionToTrophiesScript` | 0x00E9C4B0 | 0x00E9C8C0 | 0x00E9DF30 |
| 0x012EDA1C | `CV_KnotholeGladeGatesScript` | 0x00E9FCD0 | 0x00E9FF60 | 0x00EA0F00 |
| 0x012EE4AC | `CV_MazeResearchScript` | 0x00EA7800 | 0x00EA7980 | 0x00EA7EF0 |
| 0x012EE73C | `CV_MurderTwistScript` | 0x00EA8830 | 0x00EA8C10 | 0x00EAD860 |
| 0x012EF9F0 | `CV_MurderTwistFinalScript` | 0x00EAEA20 | 0x00EAED00 | 0x00EB6370 |
| 0x012F0590 | `CV_MayorsInvitationScript` | 0x00EB6D70 | 0x00EB70E0 | 0x00EB9710 |
| 0x012F136C | `CV_RandomPopulationSimScript` | 0x00EC1910 | 0x00EC1B60 | 0x00EC2860 |
| 0x012F1654 | `CV_RockTrollFirstEncounterScript` | 0x00EC3D40 | 0x00EC41E0 | 0x00EC47C0 |
| 0x012F2BE8 | `CV_SingingStonesScript` | 0x00ED10A0 | 0x00ED13A0 | 0x00ED28C0 |
| 0x012F3140 | `CV_SwordInTheStoneScript` | 0x00ED4D20 | 0x00ED5120 | 0x00ED5340 |
| 0x012F3478 | `CV_TalentlessBardScript` | 0x00ED7830 | 0x00ED7A30 | 0x00ED8210 |
| 0x012F699C | `Cguy_scriptScript` | 0x00EFA010 | 0x00EFA0A0 | 0x00EFA210 |
| 0x012F6B08 | `CProximityPodiumTestScript` | 0x00EFB1E0 | 0x00EFB270 | 0x00EFB460 |
| 0x012F6B88 | `CHitSwitchTestScript` | 0x00EFB740 | 0x00EFB7D0 | 0x00EFB9C0 |
| 0x012F6C04 | `CGuildSealTriggerTestScript` | 0x00EFBCA0 | 0x00EFBD30 | 0x00EFBF80 |
| 0x012F7330 | `CQ_CinemaTestScript` | 0x00F018B0 | 0x00F01B50 | 0x00F01D20 |

## 2. Evidence

- Slots and lengths were read from Fable.exe by a reader of the builder's and by the table check of the gate on the trial objects: 44 OK, 2 BETTER, none that stops.
- Names: the two functions and the table of all 46 classes stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb with exactly these symbols.
- The bytes of all 46 own functions equal Fable.exe, and every call and data target is the same as before.
- No copy that differs from Fable.exe is new; 25 are gone.
- Constructors and destructors that change between strong and pick-any: none.
- Used copies that differ from Fable.exe, new against HEAD: none. New definitions, new names, clashes, strong-definition clashes, local class models that are new, rows that write a header's class again: 0 each.
- Calls and data targets of all functions in the 46 objects, compared with the names of their homes: 208 functions, 0 new differences, 2 as at HEAD. Those two are in 0x00D55E90 and 0x00DBF2D0: their `Main` calls the map constructor 0x00CDBF70 by its real name (`std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>`), while the home row still has the old name `??0_Rb_tree_T_node0x24_00cdbf70`. The bytes of the copy equal Fable.exe's function, and so do its references.
- Tests: 44 tests are new. Each runs the row's own `Main` from the row's object, once to its end and once stopped at every frame. It compares every call of the game interface with an expected list, reads each binding back (name through slot 0 of the table, script, creating function, flags), runs each thread through its table, and checks that no string and no script object is left behind. The expected lists were taken from a run of the row and then compared with the statements of the source: bindings, threads, texts and calls all agree. With an empty list every test fails.

## 3. Counts by list entry

- 46 tables of the list closed.

## 4. Not checked, and left out

- Tests of 0x00D55E90 and 0x00DBF2D0 are the landed ones and stay models: they run a copy of the text, not the row's object. Reason: these two `Main` also use the movie handle, the script handles and a map of them; a test of the row's object needs stand-ins for 136 and 105 outside names, and none was written.
- The new tests follow one path through each `Main`. In 0x00DCC770 the branch `HeroTeam != 1` (thread `ProcessGameRulesGood`) is not run.
- Slot 1 of the binding table is not called by the tests; its address is compared by the table check.
- The order of functions in a linked image.
- 0x00D55E90 and 0x00DBF2D0 keep a wrong copy of the deleting destructor in slot 0 of the movie table 0x01260EF4, 0x00DBF2D0 also of the handle table 0x0127094C. The kit does not change them; they are open work, together with the other rows that have these two tables.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 5 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 3 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 2.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 2: 0x00D55E90 0x00DBF2D0 | none |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 2: 0x00D55E90 0x00DBF2D0 | 0x00D55E90 0x00DBF2D0 |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 1: 0x00DBF2D0 | 0x00DBF2D0 |

## Landing
- Queue subject: `land: the class table of the entity script binding is whole in 46 script rows (C_SCRIPTBIND_1)`
- Body: `The class table of CEntityScriptBinding ended after its first function in the objects of these script rows. The rows use the shared template now, with both virtual functions of Fable.exe, and 25 of them lose a wrong copy of ~CSpawnedFuncBase.`
