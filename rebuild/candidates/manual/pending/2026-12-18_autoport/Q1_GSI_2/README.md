# Kit Q1_GSI_2: the last seventeen CGameScriptInterface message queries call FindMostRecentMessage and their other callees through the shared headers, so 0x008ABED0 and 0x004AF3C0 take their PDB spellings

PLAN7 producer Q1 (lane A), unit class:CGameScriptInterface (queue/Q1.tsv line 1), second kit after Q1_GSI_1. These are owner rows only:
every self is already spelt (Ego_r.pdb + FableWin.pdb), and each row's body moves from the row-local stand-ins (CMessageEventManager_Retail,
CMessageEvent_Retail, CMessageEventFilter_CanBeSeenOrHeard, CQuestManager_Retail, ...) onto engine/CMessageEventManager.h,
engine/CMessageEventFilters.h, engine/CWorld.h and the other shared headers. Proven and assembled by `respell_batch.py prep / build --hand --headers`
(`logs/Q1_GSI_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 6561b459ea: 17 rows proven (leaf equal to HEAD under the renames,
LEAFEQ.tsv / RENAME.tsv), 21 renames, 0 self respells, 4 table lines, 0 lines left; predicted moves 2, tracker check matches.
Each row is also RELOCATION_MATCH v retail (single-row probes).
Gated at 6561b459ea: KIT_Q1_GSI_2_GATES_PASS in 130 s (logs/gate_Q1_GSI_2.log).

## Rows (17 owner rows; their selves are already spelt)
- Region: 0x00893470 MsgOnRegionUnloaded, 0x008934F0 MsgOnRegionPreunload (`World->PeekWorldMap().GetRegion(message->ExtraData).GetName()`).
- Quest: 0x00893610 MsgOnAnyQuestCompleted, 0x00893870 MsgOnQuestAccepted (`CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().GetRegisteredQuestFromIndex(...)`).
- Feat, boast, expression, hair: 0x008938F0 MsgOnFeatAccepted, 0x008939D0 MsgOnBoastMade (CQuestManager::CBoast GetID / GetScriptName),
  0x00893A50 RemoveBoastMessage (`manager.RemoveMessage(message)`), 0x00893B00 MsgOnExpressionPerformed and 0x00893C00 MsgOnHeroHairTypeChanged
  (`DefinitionManager->GetDefNameFromGlobalIndex(idx).GetString()`).
- Thing and flag queries: 0x00893BA0 MsgIsCutSceneSkipped, 0x00893D80 MsgOnHeroUsedTeleporter, 0x00893FF0 MsgOnHeroPickedPocket,
  0x00894080 MsgOnHeroPickedLock, 0x00894110 MsgOnFishingGameFinished, 0x00894250 MsgOnHeroRewardedWithItemsFrom (`container->GetScriptName()`).
- Tutorial: 0x008943C0 MsgIsTutorialClickedPast (CUserProfileManager::IsTutorialSystemEnabled; see Headers).
- Quest screen: 0x0089AE30 MsgOnLeavingQuestStartScreen (`message->GetPOriginator<CThing>()`, `!thing->IsDead() && thing->GetTC(&ui)`,
  `ui->GetScriptName() == quest_name`; see Headers).
Each reads GetMinWorldFrameForMessages / GetMaxWorldFrameForMessages and calls
`World->GetMessageEventManager().FindMostRecentMessage(CFilter_Bind2<IsOfType, OccuredBetween>(IsOfType(MESSAGE_EVENT_*), OccuredBetween(first, last)))`.

## Moves (2, EXPECTED_MOVES.tsv)
- 0x008ABED0 `??$FindMostRecentMessage@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_OccuredBetween@@@@@CMessageEventManager@@...`
  split_fixable -> agree_pdb. With Q1_GSI_1 (five binders) and this kit (17), every binder in the census at HEAD now calls the PDB spelling;
  the two stand-in table lines are deleted (TABLE_CHANGES.tsv). 0x0089AC80 and 0x008A9AE0, which Q1_GSI_1's README listed as binders, call
  FindAllMessages 0x006178F0, not 0x008ABED0 (census), so they are not needed for this move.
- 0x004AF3C0 ?GetRegisteredQuestFromIndex@CQuestManager@@QBEABVCCharString@@J@Z split_fixable -> agree_pdb: its only stand-in binders were
  00893610 and 00893870 (HAND.tsv pairs).
HAND.tsv also maps 0x0089AE30's row-local ?LowerBound@CInterfaceMap_Retail@CThing@@ (0x0040F020, stand-in table line deleted; 0x0040F020 itself
stays unmoved under the K02 pick-any debt) and ?Compare_00411570@@ (0x00411570, CBasicString<char>::Compare; other binders keep that line).

## Headers (two guarded add-only opt-ins; no layout change for any existing includer)
- engine/CUserProfileManager.h: FABLE_RETAIL_CUSERPROFILEMANAGER_TUTORIALSYSTEMENABLED adds the inline
  `bool IsTutorialSystemEnabled() const` (FableWin.pdb ?IsTutorialSystemEnabled@CUserProfileManager@@QBE_NXZ; inline in retail: 0x008943C0
  reads +0xD7 when the +0x0C flag is set, else +0x17) with the three members it reads. Excluded when either of the two existing layout opt-ins
  (PCMOUSELOOK_PASS24, CYLINDER_INPUT) is on.
- engine/CTCQuestCompletionUI.h: FABLE_RETAIL_CTCQUESTCOMPLETIONUI_GETSCRIPTNAME, nested in the existing POSTBOAST / DESCRIPTION block, adds
  `const CCharString& GetScriptName() const { return ScriptName; }` (FableWin.pdb ?GetScriptName@CTCQuestCompletionUI@@QBEABVCCharString@@XZ;
  retail ScriptName at +0x50).
`--headers`: 136 includers of 3 headers checked, 2 differ (accepted by the build; the gate rechecks every includer). The kit has two headers,
not one: 0x008ABED0 moves only when all 17 binders are in, and the two rows that need the opt-ins (008943C0, 0089AE30) are binders.

## Census
The census cache (FINAL_OK at 0678a6ce) predates Q1_GSI_1, so the six rows it changed had no HEAD entry and the residual-text check kept the
0x008ABED0 delete. Their HEAD texts were compiled into the cache with the census worker (`census/drv.py`, 6 rows: 008933F0 00893EC0
00893F80 008941A0 00894300 00894370); all six bind the PDB spelling of 0x008ABED0 (RESIDUAL_OK.tsv).

## T3 changes (T3_CHANGES.tsv; for the coordinator to apply at landing)
Strike nf289 (0x004AF3C0, line 87) and nf311 (0x008ABED0, line 877, amended by Q1_GSI_1).

## Behaviour tests
The 17 rows' tests are self-contained models (each defines its own copy of the member and stubs) and name no row symbol; unchanged.

**Reservation check.** `reserved.py`: all 17 rows and 0x008ABED0 / 0x004AF3C0 / 0x0040F020 / 0x00411570 free.

## Left (LEFT.tsv: none)
Not in this kit from the unit: the TC-family rows 00896a30 00896e60 0089ac80 0089b110 0089dff0 0089e4c0 0089f910 0089f9e0 0089fbb0 008a03f0
008a0cb0 (hport 0 of 11; each needs its TC class header) and the held 00890250 008913c0 00891c80 (T3 holds; retail evidence needed).

## Landing
- Queue subject: `land: Q1_GSI_2, the last seventeen CGameScriptInterface message queries call FindMostRecentMessage and the quest lookup through the shared headers, 17 rows, 2 tracker moves (PLAN7 kit Q1_GSI_2)`
- Body: `Hand header port of the remaining stand-in binders of CMessageEventManager::FindMostRecentMessage (0x008ABED0). Seventeen CGameScriptInterface message queries drop their row-local message, filter and quest-manager models for engine/CMessageEventManager.h and the other shared headers, with two guarded inline opt-ins (CUserProfileManager::IsTutorialSystemEnabled, CTCQuestCompletionUI::GetScriptName, both FableWin.pdb). Every row is leaf equal to HEAD under the callee renames and RELOCATION_MATCH against retail; 0x008ABED0 and 0x004AF3C0 GetRegisteredQuestFromIndex move to agree_pdb, and T3 lines nf289 and nf311 close.`
