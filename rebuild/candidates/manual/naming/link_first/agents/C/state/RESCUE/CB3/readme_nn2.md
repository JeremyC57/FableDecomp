# C_NONAME_2: 42 rows leave an empty destructor to the compiler

Account C kit (builder CB3), the second of the C_NONAME kits. 42 rows; no shared header and no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`) at BASESHA, gated at GATEDSHA.

**1. 27 rows of `CLevelScriptBase` are constructors; their own functions have no wrong name.** The wrong name stands in the used copy of the deleting destructor beside them in the object. The kit gives each of these rows the one line `#define FABLE_RETAIL_CLEVELSCRIPTBASE`, an existing switch of `engine/CLevelScriptBase.h`: with it the header has the class as retail has it, without the declaration `virtual ~CLevelScriptBase();`. The rows: 0x00CDD190, 0x00CDD1C0, 0x00CDD1F0, 0x00CDD220, 0x00EED0B0, 0x00EED280, 0x00EEE730, 0x00EEE9A0, 0x00EEEEA0, 0x00EEF5A0, 0x00EEF730, 0x00EEF8C0, 0x00EEFA20, 0x00EEFB80, 0x00EEFCE0, 0x00EEFE40, 0x00EEFFA0, 0x00EF9190, 0x00EF9F40, 0x00EFA420, 0x00EFAF90, 0x00EFB110, 0x00EFB670, 0x00EFBBD0, 0x00EFC190, 0x00EFC4C0, 0x00EFC8A0.

**2. Two rows have an edit of their own:**

- 0x008CC370: the declaration stands inside a line with the whole class `CCreatureAction_SheatheWeapons`. It is taken out of that line.
- 0x00A76580: the file had two hand-written classes with short class tables. It uses the shared engine/CNavQuadTreeNode.h now, with switches that the header already has, and both class tables are right in every slot. The deleting destructor calls `~CNavQuadTreeNode` (0x00A75C20) out of line, as in Fable.exe.

**3. The other 13 rows have one plain pattern: one line `virtual ~X();` is removed from the class in the row.** 0x00EA0A90, 0x00EA7A60, 0x00EA7B00, 0x00EB78B0, 0x00EB7950, 0x00EBFB00, 0x00EC7FF0, 0x00ED8050, 0x00ED80F0, 0x00EF3E20, 0x00EF3EC0, 0x00EFD9C0, 0x00F00A10.

JOINED

## 1. What changes, and why

**Problem.** The compiler puts a copy of a class's deleting destructor into every object that holds the class table. In these rows, or in the header that they include, the class declares a destructor `virtual ~X();` without a body. The copy therefore calls `~X`, and no such function exists: in Fable.exe the compiler wrote that destructor itself, it is empty, and the deleting destructor calls the base class's destructor directly. A link would look for the missing name.

**Change.** The declaration goes, by the header switch or in the row. The compiler writes the destructor again, and the copy calls what the function in Fable.exe calls. The copy is equal to Fable.exe now, call targets included.

| Row | Function of the row | Copy in its object | It called until now (no such function) | It calls now, as Fable.exe does |
|---|---|---|---|---|
| 0x008CC370 | CCreatureActionSheatheWeapons_CCreatureActionSheatheWeapons | `??_GCCreatureAction_SheatheWeapons@@UAEPAXI@Z` | `??1CCreatureAction_SheatheWeapons@@UAE@XZ` | 0x0062E900 `??1CCombatActionBase@@UAE@XZ` |
| 0x00A76580 | CNavQuadTreeNode_CNavQuadTreeNode | `??_GCNavQuadTreeNode@@UAEPAXI@Z` | `??1CANavQuadTreeNode@@UAE@XZ` | 0x00A75C20 `??1CNavQuadTreeNode@@UAE@XZ` |
| 0x00CDD190 | CLevelScriptBase_CLevelScriptBase | `??_G?$CLevelScriptBase@VCalextestData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCalextestData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00CDD1C0 | CLevelScriptBase_CLevelScriptBase | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00CDD1F0 | CLevelScriptBase_CLevelScriptBase | `??_G?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00CDD220 | CLevelScriptBase_CLevelScriptBase | `??_G?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EA0A90 | NScriptCVKnotholeGladeGatesScriptCKGGSurpriseBalverine_GetParentScript | `??_GCKGG_SurpriseBalverine@CV_KnotholeGladeGatesScript@NScript@@UAEPAXI@Z` | `??1CKGG_SurpriseBalverine@CV_KnotholeGladeGatesScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00EA7A60 | NScriptCVMazeResearchScriptCHistoryBookcase_Alloc | `??_GCHistoryBookcase@CV_MazeResearchScript@NScript@@UAEPAXI@Z` | `??1CHistoryBookcase@CV_MazeResearchScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00EA7B00 | NScriptCVMazeResearchScriptCHistoryBookcase_GetParentScript | `??_GCHistoryBookcase@CV_MazeResearchScript@NScript@@UAEPAXI@Z` | `??1CHistoryBookcase@CV_MazeResearchScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00EB78B0 | NScriptCVMayorsInvitationScriptCLadyGrey_Alloc | `??_GCLadyGrey@CV_MayorsInvitationScript@NScript@@UAEPAXI@Z` | `??1CLadyGrey@CV_MayorsInvitationScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00EB7950 | NScriptCVMayorsInvitationScriptCLadyGrey_GetParentScript | `??_GCLadyGrey@CV_MayorsInvitationScript@NScript@@UAEPAXI@Z` | `??1CLadyGrey@CV_MayorsInvitationScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00EBFB00 | NScriptCVParanoidWhispersScriptCSecretWhisperingMan_Alloc | `??_GCSecretWhisperingMan@CV_ParanoidWhispersScript@NScript@@UAEPAXI@Z` | `??1CSecretWhisperingMan@CV_ParanoidWhispersScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00EC7FF0 | NScriptCVSickChildScriptCWitch_Alloc | `??_GCWitch@CV_SickChildScript@NScript@@UAEPAXI@Z` | `??1CWitch@CV_SickChildScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00ED8050 | NScriptCVTalentlessBardScriptCTBBardSpawnPoint_Alloc | `??_GCTB_BardSpawnPoint@CV_TalentlessBardScript@NScript@@UAEPAXI@Z` | `??1CTB_BardSpawnPoint@CV_TalentlessBardScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00ED80F0 | NScriptCVTalentlessBardScriptCTBBardSpawnPoint_GetParentScript | `??_GCTB_BardSpawnPoint@CV_TalentlessBardScript@NScript@@UAEPAXI@Z` | `??1CTB_BardSpawnPoint@CV_TalentlessBardScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00EED0B0 | NScriptCalextestScript_CalextestScript | `??_G?$CLevelScriptBase@VCalextestData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCalextestData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EED0B0 | NScriptCalextestScript_CalextestScript | `??_GCalextestScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCalextestData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EED280 | NScriptCPersonalScriptalextestScript_CPersonalScriptalextestScript | `??_G?$CLevelScriptBase@VCalextestData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCalextestData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EED280 | NScriptCPersonalScriptalextestScript_CPersonalScriptalextestScript | `??_GCPersonalScript_alextestScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCalextestData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEE730 | NScriptCEmptyScript_CEmptyScript | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEE730 | NScriptCEmptyScript_CEmptyScript | `??_GCEmptyScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEE9A0 | NScriptCTestTheInventoryScript_CTestTheInventoryScript | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEE9A0 | NScriptCTestTheInventoryScript_CTestTheInventoryScript | `??_GCTestTheInventoryScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEEEA0 | NScriptCTestQuestCard1Script_CTestQuestCard1Script | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEEEA0 | NScriptCTestQuestCard1Script_CTestQuestCard1Script | `??_GCTestQuestCard1Script@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEF5A0 | NScriptCTestQuestCard2Script_CTestQuestCard2Script | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEF5A0 | NScriptCTestQuestCard2Script_CTestQuestCard2Script | `??_GCTestQuestCard2Script@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEF730 | NScriptCTestQuestCard3Script_CTestQuestCard3Script | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEF730 | NScriptCTestQuestCard3Script_CTestQuestCard3Script | `??_GCTestQuestCard3Script@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEF8C0 | NScriptCTestNewNav1Script_CTestNewNav1Script | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEF8C0 | NScriptCTestNewNav1Script_CTestNewNav1Script | `??_GCTestNewNav1Script@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEFA20 | NScriptCTestNewNav2Script_CTestNewNav2Script | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEFA20 | NScriptCTestNewNav2Script_CTestNewNav2Script | `??_GCTestNewNav2Script@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEFB80 | NScriptCTestNewNav3Script_CTestNewNav3Script | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEFB80 | NScriptCTestNewNav3Script_CTestNewNav3Script | `??_GCTestNewNav3Script@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEFCE0 | NScriptCTestNewNav4Script_CTestNewNav4Script | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEFCE0 | NScriptCTestNewNav4Script_CTestNewNav4Script | `??_GCTestNewNav4Script@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEFE40 | NScriptCTestNewNav5Script_CTestNewNav5Script | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEFE40 | NScriptCTestNewNav5Script_CTestNewNav5Script | `??_GCTestNewNav5Script@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEFFA0 | NScriptCPersonalScriptEmptyScript_CPersonalScriptEmptyScript | `??_G?$CLevelScriptBase@VCEmptyData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EEFFA0 | NScriptCPersonalScriptEmptyScript_CPersonalScriptEmptyScript | `??_GCPersonalScript_EmptyScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCEmptyData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EF3E20 | NScriptCPersonalScriptEmptyScriptCLeader_Alloc | `??_GCLeader@CPersonalScript_EmptyScript@NScript@@UAEPAXI@Z` | `??1CLeader@CPersonalScript_EmptyScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00EF3EC0 | NScriptCPersonalScriptEmptyScriptCLeader_GetParentScript | `??_GCLeader@CPersonalScript_EmptyScript@NScript@@UAEPAXI@Z` | `??1CLeader@CPersonalScript_EmptyScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00EF9190 | NScriptCjosstestscriptsScript_CjosstestscriptsScript | `??_G?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EF9190 | NScriptCjosstestscriptsScript_CjosstestscriptsScript | `??_GCjoss_test_scriptsScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EF9F40 | NScriptCguyscriptScript_CguyscriptScript | `??_G?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EF9F40 | NScriptCguyscriptScript_CguyscriptScript | `??_GCguy_scriptScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFA420 | NScriptCbanditlevelcutsceneScript_CbanditlevelcutsceneScript | `??_G?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFA420 | NScriptCbanditlevelcutsceneScript_CbanditlevelcutsceneScript | `??_GCbandit_level_cutsceneScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCjoss_test_scriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFAF90 | NScriptCDanyalTestScriptsScript_CDanyalTestScriptsScript | `??_G?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFAF90 | NScriptCDanyalTestScriptsScript_CDanyalTestScriptsScript | `??_GCDanyalTestScriptsScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFB110 | NScriptCProximityPodiumTestScript_CProximityPodiumTestScript | `??_G?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFB110 | NScriptCProximityPodiumTestScript_CProximityPodiumTestScript | `??_GCProximityPodiumTestScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFB670 | NScriptCHitSwitchTestScript_CHitSwitchTestScript | `??_G?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFB670 | NScriptCHitSwitchTestScript_CHitSwitchTestScript | `??_GCHitSwitchTestScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFBBD0 | NScriptCGuildSealTriggerTestScript_CGuildSealTriggerTestScript | `??_G?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFBBD0 | NScriptCGuildSealTriggerTestScript_CGuildSealTriggerTestScript | `??_GCGuildSealTriggerTestScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFC190 | NScriptCHeroTurningDebuggerScript_CHeroTurningDebuggerScript | `??_G?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFC190 | NScriptCHeroTurningDebuggerScript_CHeroTurningDebuggerScript | `??_GCHeroTurningDebuggerScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFC4C0 | NScriptCPersonalScriptAardvarkScript_CPersonalScriptAardvarkScript | `??_G?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFC4C0 | NScriptCPersonalScriptAardvarkScript_CPersonalScriptAardvarkScript | `??_GCPersonalScript_AardvarkScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFC8A0 | NScriptCPersonalScriptAardvarkScript_OnPersist | `??_G?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFC8A0 | NScriptCPersonalScriptAardvarkScript_OnPersist | `??_GCPersonalScript_AardvarkScript@NScript@@UAEPAXI@Z` | `??1?$CLevelScriptBase@VCDanyalTestScriptsData@NScript@@@@UAE@XZ` | 0x00CBD510 `??1CScriptBase@@UAE@XZ` |
| 0x00EFD9C0 | NScriptCMarkTestScriptsScriptCShopKeeper_Alloc | `??_GCShopKeeper@CMarkTestScriptsScript@NScript@@UAEPAXI@Z` | `??1CShopKeeper@CMarkTestScriptsScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |
| 0x00F00A10 | NScriptCOracleMinigameTestScriptCGamesmasterOracleMarker_Alloc | `??_GCGamesmasterOracleMarker@COracleMinigameTestScript@NScript@@UAEPAXI@Z` | `??1CGamesmasterOracleMarker@COracleMinigameTestScript@NScript@@UAE@XZ` | 0x00F35B40 `??1CEntityScriptBase@@UAE@XZ` |

**Effect, measured on the objects before and after** (every section except debug data): EFFECT

**Records.** No name changes.

## 2. Evidence

- **Copies**: each copy named in the table equals the function of that name in Fable.exe after the change, in bytes and in call targets (section "Used copies" of the build's checks).
- **The rows' own functions** keep their bytes and their calls.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- The kit closes 65 lines of the list of names without a landed function, in 42 rows.

## 4. Not checked, and left out

- Other rows of the same list are in C_NONAME_1, C_NONAME_3 and C_NONAME_4, or wait for a name.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 42 rows leave the empty destructor to the compiler (C_NONAME_2)`
- Body: `The classes in these rows declared a destructor that has no function in Fable.exe, so the deleting destructor in their objects called a name that nothing defines. 27 rows take the retail form of CLevelScriptBase from its header, the others drop the declaration. The copies call what Fable.exe calls now. No row's function changes a byte.`
