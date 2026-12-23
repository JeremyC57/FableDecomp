// CTCInventoryQuests::DeactivateSelectedTestQuest() -- in test-quest mode, completes and deactivates the highlighted test quest and runs its "out" ini script when one is named and present
// Leaf: ?DeactivateSelectedTestQuest@CTCInventoryQuests@@QAEXXZ
// Pick-any: ?Release@?$CDefPointer@$$CBVCInventoryDef@@@@QAEXXZ (home 0x00484FF9) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Pick-any: ??1?$CDefPointer@$$CBVCInventoryDef@@@@QAE@XZ (home 0x0048548B) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Pick-any: ??$_Construct@VCRGBColour@@V1@@std@@YIXPAVCRGBColour@@ABV1@@Z (home 0x0045BB8F) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0061AC60, 252 bytes (+ int3 padding), esp frame (speed TU).
// Callees: GetTestQuestsToDisplay 0x0061A8A0, CQuestManager::SetQuestAsCompleted 0x004B1D30, OnQuestFinishScreenDisplayed 0x004B0160 (only
//   while the global flag 0x01375741 is set), DeactivateQuest 0x004B43D0, CCharString::operator!=(const char*) 0x0099E960, operator+(const
//   char*, const CCharString&), ToWideString 0x0099E480, ~CCharString 0x0099EAE0, CAFile::PathExists 0x00999230 (__fastcall), CConsole::Get
//   0x00414C90 and RunScript 0x009EC890, ~CWideString 0x0099B510, the CTestQuest range destructor 0x004ABD90, free 0x00BFEA14.
// TU: Option S thin row: the unit of 0x0061A8A0 holds this function behind GetTestQuestsToDisplay, as in retail's tc_inventory_quests.obj.
#include "../src/compiled/00/61/CTCInventoryQuests_GetTestQuestsToDisplay_0061a8a0.cpp"
