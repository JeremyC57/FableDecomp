// CTCInventoryQuests::ActivateSelectedTestQuest() -- in test-quest mode, runs the highlighted test quest's ini script when named and present, restarts the quest from scratch (deactivate, clear its persisted script, load its HSP) and activates it, through its quest card when one is named
// Leaf: ?ActivateSelectedTestQuest@CTCInventoryQuests@@QAEXXZ
// Pick-any: ?Release@?$CDefPointer@$$CBVCInventoryDef@@@@QAEXXZ (home 0x00484FF9) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Pick-any: ??1?$CDefPointer@$$CBVCInventoryDef@@@@QAE@XZ (home 0x0048548B) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Pick-any: ??$_Construct@VCRGBColour@@V1@@std@@YIXPAVCRGBColour@@ABV1@@Z (home 0x0045BB8F) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0061AB30, 293 bytes (+ int3 padding), esp frame (speed TU); the twin of 0x0061AC60.
// Callees: GetTestQuestsToDisplay 0x0061A8A0, CQuestManager::DeactivateQuest 0x004B43D0, ClearQuestPersistScript 0x004B39B0, ActivateTestQuestCard
//   0x004B4C50 and ActivateQuest 0x004B4A10 (the global quest manager 0x013B89FC), CTCBase::GetWorld 0x00686A70, CWorld::TeleportHeroToHSP
//   0x004A0940, CCharString::operator!=(const char*) 0x0099E960, operator+(const char*, const CCharString&), ToWideString 0x0099E480,
//   ~CCharString 0x0099EAE0, CAFile::PathExists 0x00999230 (__fastcall), CConsole::Get 0x00414C90 and RunScript 0x009EC890, ~CWideString
//   0x0099B510, the CTestQuest range destructor 0x004ABD90, free 0x00BFEA14.
// TU: Option S thin row: the unit of 0x0061A8A0 holds this function behind GetTestQuestsToDisplay, as in retail's tc_inventory_quests.obj.
#include "../src/compiled/00/61/CTCInventoryQuests_GetTestQuestsToDisplay_0061a8a0.cpp"
