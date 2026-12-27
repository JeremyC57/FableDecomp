# C_SPAWNEDHDR_4: 101 script rows call the destructor of the thread's predicate pointer, as Fable.exe does

Account C kit, made on C's second machine. The fourth kit after C_SPAWNEDHDR_1 (landed in fee70ac390), with the same line. 101 rows, one line more in each, 0 test changed. No shared header, no name and no compiler flag changes. No home changes its selection (strong or pick-any). No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 92fa40b96f, gated at 78ba56a260.

**On top: what needs reading**

- **Made anew from HEAD's text.** Older drafts of the kits C_SPAWNEDHDR_2, _3 and _4 exist; nothing of them is used. Each row is HEAD's text plus one line.
- **Comment besides the one line:** the build wrote the full `// Leaf:` name of the function into 3 rows: 0x00EEED20 (made full), 0x00F01EB0 (new), 0x00F0F680 (made full). The names are the ones the rows are landed under.
- **The line is scaffolding, not retail (declared only):** `#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY`. The switch is in engine/CSpawnedFuncBase.h since C_SPAWNEDHDR_1.
- **One exception, the same in 101 of 101 objects:** the copy of `??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ` goes, and the object calls the landed row 0x00CDD4F0 instead (section 2).
- **98 of 101 rows have every class table right now; 3 keep one wrong table**, as at HEAD (section 3).
- **The kit corrects copies and tables; it cures no fault in behaviour.** The copy before released the predicate in the same way, written out in place.

## 1. What changes, and why

**Problem.** Each of these objects holds a copy of `??1CSpawnedFuncBase@@UAE@XZ` (home 0x00CDD4C0), and the deleting destructor of the row's thread class calls it. That deleting destructor stands in slot 0 of a class table. Fable.exe's function has 35 bytes and calls the destructor of its predicate pointer at 0x00CDD4F0. The copies had 76 bytes with that destructor expanded.

**Cure.** With the switch the header declares the pointer's destructor without a body, so the compiler calls it. The copy of `~CSpawnedFuncBase` equals 0x00CDD4C0 in all 101 objects.

## 2. Evidence

- **HEAD's object against the new one, every row** (all sections except debug data; logs/control/SPAWNED_COPIES.tsv, made by logs/hdrcmp.py of C_SPAWNEDHDR_1): only `~CSpawnedFuncBase` changes, only the copy of the pointer's destructor goes, nothing comes.
- **The function that is called now is landed under exactly this name.** 0x00CDD4F0 has the name in self_symbols.tsv and in reloc_bindings.tsv. Its source is `rebuild/src/compiled/00/cd/DestvalstdallocatorCCountedPointerQuadricOptimiserInternalsCOptimisedPrimitiveCC_COptimisedPrimitive_00cdd4f0.cpp`. The file name is old; the text defines `template CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer();`.
- **Fable.exe calls the home.** 101 deleting destructors in the 101 rows refer to `~CSpawnedFuncBase`; each call in Fable.exe goes to 0x00CDD4C0. Table below.
- **Before the build, on 4b37a93047:** own functions equal in 101 of 101 rows; calls and data targets of 425 functions compared with their homes, 0 new wrong names, 0 as at HEAD; 893 symbols that stand in both objects keep their selection; strong-definition check 0 clashes; 0 new class models in the rows.
- **On the built objects:** the comparison above, 101 of 101 rows. Access letters of every name in the objects against the PDBs (access_def.py): objects 101 of 101 missing none | names with another letter 0.
- **Tests.** 101 rows keep their landed test. No test changes.

| Row | Own function | Function that refers to 0x00CDD4C0 | It stands at | Call to 0x00CDD4C0 at |
|---|---|---|---|---|
| 0x00EE56D0 | equal | `??_G?$CSpawnedFunc@VCV_TourGuideScript@NScript@@@@UAEPAXI@Z` | 0x00EE56D0 | 0x00EE56D3 |
| 0x00EE57B0 | equal | `??_G?$CSpawnedFunc@VCV_TourGuideScript@NScript@@@@UAEPAXI@Z` | 0x00EE56D0 | 0x00EE56D3 |
| 0x00EE6DF0 | equal | `??_G?$CSpawnedFunc@VCV_TrophyDealerScript@NScript@@@@UAEPAXI@Z` | 0x00EE76A0 | 0x00EE76A3 |
| 0x00EE8210 | equal | `??_G?$CSpawnedFunc@VCCS_OakValeRevisitedScript@NScript@@@@UAEPAXI@Z` | 0x00EE82B0 | 0x00EE82B3 |
| 0x00EE82B0 | equal | `??_G?$CSpawnedFunc@VCCS_OakValeRevisitedScript@NScript@@@@UAEPAXI@Z` | 0x00EE82B0 | 0x00EE82B3 |
| 0x00EE8EB0 | equal | `??_G?$CSpawnedFunc@VCGlobal_WatchForHeroDeathScript@NScript@@@@UAEPAXI@Z` | 0x00EE9080 | 0x00EE9083 |
| 0x00EE8F50 | equal | `??_G?$CSpawnedFunc@VCGlobal_WatchForHeroDeathScript@NScript@@@@UAEPAXI@Z` | 0x00EE9080 | 0x00EE9083 |
| 0x00EE9080 | equal | `??_G?$CSpawnedFunc@VCGlobal_WatchForHeroDeathScript@NScript@@@@UAEPAXI@Z` | 0x00EE9080 | 0x00EE9083 |
| 0x00EE9120 | equal | `??_G?$CSpawnedFunc@VCGlobal_DebugCycleThroughSpeechScript@NScript@@@@UAEPAXI@Z` | 0x00EE91C0 | 0x00EE91C3 |
| 0x00EE91C0 | equal | `??_G?$CSpawnedFunc@VCGlobal_DebugCycleThroughSpeechScript@NScript@@@@UAEPAXI@Z` | 0x00EE91C0 | 0x00EE91C3 |
| 0x00EE94D0 | equal | `??_G?$CSpawnedFunc@VCExpression_FishScript@NScript@@@@UAEPAXI@Z` | 0x00EE9570 | 0x00EE9573 |
| 0x00EE9570 | equal | `??_G?$CSpawnedFunc@VCExpression_FishScript@NScript@@@@UAEPAXI@Z` | 0x00EE9570 | 0x00EE9573 |
| 0x00EE9F80 | equal | `??_G?$CSpawnedFunc@VCExpression_FollowScript@NScript@@@@UAEPAXI@Z` | 0x00EEA3C0 | 0x00EEA3C3 |
| 0x00EEA3C0 | equal | `??_G?$CSpawnedFunc@VCExpression_FollowScript@NScript@@@@UAEPAXI@Z` | 0x00EEA3C0 | 0x00EEA3C3 |
| 0x00EEA680 | equal | `??_G?$CSpawnedFunc@VCExpression_WaitScript@NScript@@@@UAEPAXI@Z` | 0x00EEA720 | 0x00EEA723 |
| 0x00EEA720 | equal | `??_G?$CSpawnedFunc@VCExpression_WaitScript@NScript@@@@UAEPAXI@Z` | 0x00EEA720 | 0x00EEA723 |
| 0x00EEADB0 | equal | `??_G?$CSpawnedFunc@VCExpression_DigScript@NScript@@@@UAEPAXI@Z` | 0x00EEAE50 | 0x00EEAE53 |
| 0x00EEAE50 | equal | `??_G?$CSpawnedFunc@VCExpression_DigScript@NScript@@@@UAEPAXI@Z` | 0x00EEAE50 | 0x00EEAE53 |
| 0x00EEB670 | equal | `??_G?$CSpawnedFunc@VCExpression_PickpocketScript@NScript@@@@UAEPAXI@Z` | 0x00EEB710 | 0x00EEB713 |
| 0x00EEB710 | equal | `??_G?$CSpawnedFunc@VCExpression_PickpocketScript@NScript@@@@UAEPAXI@Z` | 0x00EEB710 | 0x00EEB713 |
| 0x00EEBCB0 | equal | `??_G?$CSpawnedFunc@VCExpression_PicklockScript@NScript@@@@UAEPAXI@Z` | 0x00EEBD50 | 0x00EEBD53 |
| 0x00EEBD50 | equal | `??_G?$CSpawnedFunc@VCExpression_PicklockScript@NScript@@@@UAEPAXI@Z` | 0x00EEBD50 | 0x00EEBD53 |
| 0x00EEC2D0 | equal | `??_G?$CSpawnedFunc@VCExpression_StealScript@NScript@@@@UAEPAXI@Z` | 0x00EEC370 | 0x00EEC373 |
| 0x00EEC370 | equal | `??_G?$CSpawnedFunc@VCExpression_StealScript@NScript@@@@UAEPAXI@Z` | 0x00EEC370 | 0x00EEC373 |
| 0x00EEC690 | equal | `??_G?$CSpawnedFunc@VCGlobal_GiveHeroItemsFromRewardChestScript@NScript@@@@UAEPAXI@Z` | 0x00EEC730 | 0x00EEC733 |
| 0x00EEC730 | equal | `??_G?$CSpawnedFunc@VCGlobal_GiveHeroItemsFromRewardChestScript@NScript@@@@UAEPAXI@Z` | 0x00EEC730 | 0x00EEC733 |
| 0x00EEC7D0 | equal | `??_G?$CSpawnedFunc@VCGlobal_OpenChestScript@NScript@@@@UAEPAXI@Z` | 0x00EEC870 | 0x00EEC873 |
| 0x00EEC870 | equal | `??_G?$CSpawnedFunc@VCGlobal_OpenChestScript@NScript@@@@UAEPAXI@Z` | 0x00EEC870 | 0x00EEC873 |
| 0x00EECF70 | equal | `??_G?$CSpawnedFunc@VCGlobal_ToggleTimeDisplayScript@NScript@@@@UAEPAXI@Z` | 0x00EED010 | 0x00EED013 |
| 0x00EED010 | equal | `??_G?$CSpawnedFunc@VCGlobal_ToggleTimeDisplayScript@NScript@@@@UAEPAXI@Z` | 0x00EED010 | 0x00EED013 |
| 0x00EED160 | equal | `??_G?$CSpawnedFunc@VCalextestScript@NScript@@@@UAEPAXI@Z` | 0x00EED200 | 0x00EED203 |
| 0x00EED200 | equal | `??_G?$CSpawnedFunc@VCalextestScript@NScript@@@@UAEPAXI@Z` | 0x00EED200 | 0x00EED203 |
| 0x00EED2C0 | equal | `??_G?$CSpawnedFunc@VCPersonalScript_alextestScript@NScript@@@@UAEPAXI@Z` | 0x00EEDBA0 | 0x00EEDBA3 |
| 0x00EEDBA0 | equal | `??_G?$CSpawnedFunc@VCPersonalScript_alextestScript@NScript@@@@UAEPAXI@Z` | 0x00EEDBA0 | 0x00EEDBA3 |
| 0x00EEE760 | equal | `??_G?$CSpawnedFunc@VCEmptyScript@NScript@@@@UAEPAXI@Z` | 0x00EEE920 | 0x00EEE923 |
| 0x00EEE800 | equal | `??_G?$CSpawnedFunc@VCEmptyScript@NScript@@@@UAEPAXI@Z` | 0x00EEE920 | 0x00EEE923 |
| 0x00EEE920 | equal | `??_G?$CSpawnedFunc@VCEmptyScript@NScript@@@@UAEPAXI@Z` | 0x00EEE920 | 0x00EEE923 |
| 0x00EEE9D0 | equal | `??_G?$CSpawnedFunc@VCTestTheInventoryScript@NScript@@@@UAEPAXI@Z` | 0x00EEEA70 | 0x00EEEA73 |
| 0x00EEEA70 | equal | `??_G?$CSpawnedFunc@VCTestTheInventoryScript@NScript@@@@UAEPAXI@Z` | 0x00EEEA70 | 0x00EEEA73 |
| 0x00EEEA90 | equal | `??_G?$CSpawnedFunc0@VCTestTheInventoryScript@NScript@@@@UAEPAXI@Z` (slot 0 of 0x012F59AC) | 0x00EEEA70 | 0x00EEEA73 |
| 0x00EEEC00 | equal | `??_G?$CSpawnedFunc@VCTestTheInventoryScript@NScript@@@@UAEPAXI@Z` | 0x00EEEA70 | 0x00EEEA73 |
| 0x00EEED20 | equal | `??_G?$CSpawnedFunc0@UCTestTheInventoryScript@@@@UAEPAXI@Z` (slot 0 of 0x012F59AC) | 0x00EEEA70 | 0x00EEEA73 |
| 0x00EEEED0 | equal | `??_G?$CSpawnedFunc@VCTestQuestCard1Script@NScript@@@@UAEPAXI@Z` | 0x00EEF520 | 0x00EEF523 |
| 0x00EEEF70 | equal | `??_G?$CSpawnedFunc@VCTestQuestCard1Script@NScript@@@@UAEPAXI@Z` | 0x00EEF520 | 0x00EEF523 |
| 0x00EEF520 | equal | `??_G?$CSpawnedFunc@VCTestQuestCard1Script@NScript@@@@UAEPAXI@Z` | 0x00EEF520 | 0x00EEF523 |
| 0x00EEF610 | equal | `??_G?$CSpawnedFunc@VCTestQuestCard2Script@NScript@@@@UAEPAXI@Z` | 0x00EEF6B0 | 0x00EEF6B3 |
| 0x00EEF6B0 | equal | `??_G?$CSpawnedFunc@VCTestQuestCard2Script@NScript@@@@UAEPAXI@Z` | 0x00EEF6B0 | 0x00EEF6B3 |
| 0x00EEF7A0 | equal | `??_G?$CSpawnedFunc@VCTestQuestCard3Script@NScript@@@@UAEPAXI@Z` | 0x00EEF840 | 0x00EEF843 |
| 0x00EEF840 | equal | `??_G?$CSpawnedFunc@VCTestQuestCard3Script@NScript@@@@UAEPAXI@Z` | 0x00EEF840 | 0x00EEF843 |
| 0x00EEF900 | equal | `??_G?$CSpawnedFunc@VCTestNewNav1Script@NScript@@@@UAEPAXI@Z` | 0x00EEF9A0 | 0x00EEF9A3 |
| 0x00EEF9A0 | equal | `??_G?$CSpawnedFunc@VCTestNewNav1Script@NScript@@@@UAEPAXI@Z` | 0x00EEF9A0 | 0x00EEF9A3 |
| 0x00EEFA60 | equal | `??_G?$CSpawnedFunc@VCTestNewNav2Script@NScript@@@@UAEPAXI@Z` | 0x00EEFB00 | 0x00EEFB03 |
| 0x00EEFB00 | equal | `??_G?$CSpawnedFunc@VCTestNewNav2Script@NScript@@@@UAEPAXI@Z` | 0x00EEFB00 | 0x00EEFB03 |
| 0x00EEFBC0 | equal | `??_G?$CSpawnedFunc@VCTestNewNav3Script@NScript@@@@UAEPAXI@Z` | 0x00EEFC60 | 0x00EEFC63 |
| 0x00EEFC60 | equal | `??_G?$CSpawnedFunc@VCTestNewNav3Script@NScript@@@@UAEPAXI@Z` | 0x00EEFC60 | 0x00EEFC63 |
| 0x00EEFD20 | equal | `??_G?$CSpawnedFunc@VCTestNewNav4Script@NScript@@@@UAEPAXI@Z` | 0x00EEFDC0 | 0x00EEFDC3 |
| 0x00EEFDC0 | equal | `??_G?$CSpawnedFunc@VCTestNewNav4Script@NScript@@@@UAEPAXI@Z` | 0x00EEFDC0 | 0x00EEFDC3 |
| 0x00EEFE80 | equal | `??_G?$CSpawnedFunc@VCTestNewNav5Script@NScript@@@@UAEPAXI@Z` | 0x00EEFF20 | 0x00EEFF23 |
| 0x00EEFF20 | equal | `??_G?$CSpawnedFunc@VCTestNewNav5Script@NScript@@@@UAEPAXI@Z` | 0x00EEFF20 | 0x00EEFF23 |
| 0x00EEFFD0 | equal | `??_G?$CSpawnedFunc@VCPersonalScript_EmptyScript@NScript@@@@UAEPAXI@Z` | 0x00EF0070 | 0x00EF0073 |
| 0x00EF0070 | equal | `??_G?$CSpawnedFunc@VCPersonalScript_EmptyScript@NScript@@@@UAEPAXI@Z` | 0x00EF0070 | 0x00EF0073 |
| 0x00EF8D00 | equal | `??_G?$CSpawnedFunc1@VCPersonalScript_EmptyScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00EF8D00 | 0x00EF8D0D |
| 0x00EF91C0 | equal | `??_G?$CSpawnedFunc@VCjoss_test_scriptsScript@NScript@@@@UAEPAXI@Z` | 0x00EF9260 | 0x00EF9263 |
| 0x00EF9260 | equal | `??_G?$CSpawnedFunc@VCjoss_test_scriptsScript@NScript@@@@UAEPAXI@Z` | 0x00EF9260 | 0x00EF9263 |
| 0x00EF9F70 | equal | `??_G?$CSpawnedFunc@VCguy_scriptScript@NScript@@@@UAEPAXI@Z` | 0x00EFA370 | 0x00EFA373 |
| 0x00EFA370 | equal | `??_G?$CSpawnedFunc@VCguy_scriptScript@NScript@@@@UAEPAXI@Z` | 0x00EFA370 | 0x00EFA373 |
| 0x00EFA450 | equal | `??_G?$CSpawnedFunc@VCbandit_level_cutsceneScript@NScript@@@@UAEPAXI@Z` | 0x00EFAEE0 | 0x00EFAEE3 |
| 0x00EFAEE0 | equal | `??_G?$CSpawnedFunc@VCbandit_level_cutsceneScript@NScript@@@@UAEPAXI@Z` | 0x00EFAEE0 | 0x00EFAEE3 |
| 0x00EFAFF0 | equal | `??_G?$CSpawnedFunc@VCDanyalTestScriptsScript@NScript@@@@UAEPAXI@Z` | 0x00EFB090 | 0x00EFB093 |
| 0x00EFB090 | equal | `??_G?$CSpawnedFunc@VCDanyalTestScriptsScript@NScript@@@@UAEPAXI@Z` | 0x00EFB090 | 0x00EFB093 |
| 0x00EFB140 | equal | `??_G?$CSpawnedFunc@VCProximityPodiumTestScript@NScript@@@@UAEPAXI@Z` | 0x00EFB5C0 | 0x00EFB5C3 |
| 0x00EFB5C0 | equal | `??_G?$CSpawnedFunc@VCProximityPodiumTestScript@NScript@@@@UAEPAXI@Z` | 0x00EFB5C0 | 0x00EFB5C3 |
| 0x00EFB6A0 | equal | `??_G?$CSpawnedFunc@VCHitSwitchTestScript@NScript@@@@UAEPAXI@Z` | 0x00EFBB20 | 0x00EFBB23 |
| 0x00EFBB20 | equal | `??_G?$CSpawnedFunc@VCHitSwitchTestScript@NScript@@@@UAEPAXI@Z` | 0x00EFBB20 | 0x00EFBB23 |
| 0x00EFBC00 | equal | `??_G?$CSpawnedFunc@VCGuildSealTriggerTestScript@NScript@@@@UAEPAXI@Z` | 0x00EFC0E0 | 0x00EFC0E3 |
| 0x00EFC0E0 | equal | `??_G?$CSpawnedFunc@VCGuildSealTriggerTestScript@NScript@@@@UAEPAXI@Z` | 0x00EFC0E0 | 0x00EFC0E3 |
| 0x00EFC1C0 | equal | `??_G?$CSpawnedFunc@VCHeroTurningDebuggerScript@NScript@@@@UAEPAXI@Z` | 0x00EFC440 | 0x00EFC443 |
| 0x00EFC260 | equal | `??_G?$CSpawnedFunc@VCHeroTurningDebuggerScript@NScript@@@@UAEPAXI@Z` | 0x00EFC440 | 0x00EFC443 |
| 0x00EFC440 | equal | `??_G?$CSpawnedFunc@VCHeroTurningDebuggerScript@NScript@@@@UAEPAXI@Z` | 0x00EFC440 | 0x00EFC443 |
| 0x00EFC7E0 | equal | `??_G?$CSpawnedFunc@VCPersonalScript_AardvarkScript@NScript@@@@UAEPAXI@Z` | 0x00EFC880 | 0x00EFC883 |
| 0x00EFC880 | equal | `??_G?$CSpawnedFunc@VCPersonalScript_AardvarkScript@NScript@@@@UAEPAXI@Z` | 0x00EFC880 | 0x00EFC883 |
| 0x00EFC960 | equal | `??_G?$CSpawnedFunc@VCMarkTestScriptsScript@NScript@@@@UAEPAXI@Z` | 0x00EFDBF0 | 0x00EFDBF3 |
| 0x00EFDBF0 | equal | `??_G?$CSpawnedFunc@VCMarkTestScriptsScript@NScript@@@@UAEPAXI@Z` | 0x00EFDBF0 | 0x00EFDBF3 |
| 0x00EFE410 | equal | `??_G?$CSpawnedFunc@VCBenTestScriptsScript@NScript@@@@UAEPAXI@Z` | 0x00EFEFB0 | 0x00EFEFB3 |
| 0x00EFEFB0 | equal | `??_G?$CSpawnedFunc@VCBenTestScriptsScript@NScript@@@@UAEPAXI@Z` | 0x00EFEFB0 | 0x00EFEFB3 |
| 0x00EFF090 | equal | `??_G?$CSpawnedFunc@VCTonyTestScriptsScript@NScript@@@@UAEPAXI@Z` | 0x00EFF720 | 0x00EFF723 |
| 0x00EFF720 | equal | `??_G?$CSpawnedFunc@VCTonyTestScriptsScript@NScript@@@@UAEPAXI@Z` | 0x00EFF720 | 0x00EFF723 |
| 0x00EFF800 | equal | `??_G?$CSpawnedFunc@VCShowTargetedThingHealthScript@NScript@@@@UAEPAXI@Z` | 0x00EFFCB0 | 0x00EFFCB3 |
| 0x00EFF8A0 | equal | `??_G?$CSpawnedFunc@VCShowTargetedThingHealthScript@NScript@@@@UAEPAXI@Z` | 0x00EFFCB0 | 0x00EFFCB3 |
| 0x00EFFCB0 | equal | `??_G?$CSpawnedFunc@VCShowTargetedThingHealthScript@NScript@@@@UAEPAXI@Z` | 0x00EFFCB0 | 0x00EFFCB3 |
| 0x00EFFD70 | equal | `??_G?$CSpawnedFunc@VCOracleMinigameTestScript@NScript@@@@UAEPAXI@Z` | 0x00F012B0 | 0x00F012B3 |
| 0x00F012B0 | equal | `??_G?$CSpawnedFunc@VCOracleMinigameTestScript@NScript@@@@UAEPAXI@Z` | 0x00F012B0 | 0x00F012B3 |
| 0x00F013C0 | equal | `??_G?$CSpawnedFunc@VCCS_PlayCutsceneScript@NScript@@@@UAEPAXI@Z` | 0x00F01460 | 0x00F01463 |
| 0x00F01460 | equal | `??_G?$CSpawnedFunc@VCCS_PlayCutsceneScript@NScript@@@@UAEPAXI@Z` | 0x00F01460 | 0x00F01463 |
| 0x00F017F0 | equal | `??_G?$CSpawnedFunc@VCQ_CinemaTestScript@NScript@@@@UAEPAXI@Z` | 0x00F01890 | 0x00F01893 |
| 0x00F01890 | equal | `??_G?$CSpawnedFunc@VCQ_CinemaTestScript@NScript@@@@UAEPAXI@Z` | 0x00F01890 | 0x00F01893 |
| 0x00F01EB0 | equal | `??_G?$CSpawnedFunc@VCQ_CinemaTestScript@NScript@@@@UAEPAXI@Z` | 0x00F01890 | 0x00F01893 |
| 0x00F024C0 | equal | `??_G?$CSpawnedFunc@VCQ_AmbushTradersScript@NScript@@@@UAEPAXI@Z` | 0x00CF95F0 | 0x00CF95F3 |
| 0x00F09C70 | equal | `??_G?$CSpawnedFunc1@VCQ_AmbushTradersScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00F09C70 | 0x00F09C7D |
| 0x00F0B130 | equal | `??_G?$CSpawnedFunc@VCQ_AmbushTradersScript@NScript@@@@UAEPAXI@Z` | 0x00CF95F0 | 0x00CF95F3 |
| 0x00F0F680 | equal | `??_G?$CSpawnedFunc@VCQ_AmbushTradersScript@NScript@@@@UAEPAXI@Z` | 0x00CF95F0 | 0x00CF95F3 |

## 3. Counts by list entry

A table counts as right only when all its slots have the right names and no function that it reaches in the object differs from its home: slot functions and the functions they call. Counted by table and with uc_count.py (all used copies that differ).

- **Every class table right: 98 rows**, all but the 3 below.
- **One table still wrong, as at HEAD: 3 rows.** Their thread's table is cured of `~CSpawnedFuncBase`; another used copy differs from its home:

- 0x00EEEA90: `?SuspendableProcess@?$CSpawnedFunc0@VCTestTheInventoryScript@NScript@@@@UAEXXZ` (home 0x00EEEA60)
- 0x00EEED20: `?SuspendableProcess@?$CSpawnedFunc0@UCTestTheInventoryScript@@@@UAEXXZ` (home 0x00EEEA60)
- 0x00EEEF70: `?IsAlive@CScriptThing@@UBE_NXZ` (home 0x004AB130)

## 4. Not checked, and left out

- The copies named above are not cured here; a later kit takes them.
- **Four wrong names that A's editor ED4 planned to correct stay open, cured by C_SPAWNEDPROC_1:** in 0x00EEEA90 the class table of `CSpawnedFunc0`; in 0x00EEED20 the same table, and `TestForLampOn` and `TestForLampOff` of a class outside `NScript`.
- 40 more rows have the wrong `~CSpawnedFuncBase` and a second wrong copy; they follow later.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 4 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 3 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 1.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?SuspendableProcess@?$CSpawnedFunc0@VCTestTheInventoryScript@NScript@@@@UAEXXZ` | 0x00EEEA60 | 1: 0x00EEEA90 | 0x00EEEA90 |
| `?SuspendableProcess@?$CSpawnedFunc0@UCTestTheInventoryScript@@@@UAEXXZ` | 0x00EEEA60 | 1: 0x00EEED20 | 0x00EEED20 |
| `?IsAlive@CScriptThing@@UBE_NXZ` | 0x004AB130 | 1: 0x00EEEF70 | 0x00EEEF70 |
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 1: 0x00F0B130 | none |

## Landing
- Queue subject: `land: 101 more script rows make retail's own ~CSpawnedFuncBase (C_SPAWNEDHDR_4)`
- Body: `Retail's ~CSpawnedFuncBase calls the destructor of its predicate pointer; the copies in these rows had it written out. The rows set the switch that C_SPAWNEDHDR_1 brought; no own function changes.`
