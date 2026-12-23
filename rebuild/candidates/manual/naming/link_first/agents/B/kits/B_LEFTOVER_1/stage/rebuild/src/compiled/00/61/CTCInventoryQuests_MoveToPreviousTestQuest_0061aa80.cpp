// CTCInventoryQuests::MoveToPreviousTestQuest() -- in the test-quest list mode, selects the previous displayed test quest (wrapping to the last and scrolling the window of 12 rows along)
// Leaf: ?MoveToPreviousTestQuest@CTCInventoryQuests@@QAEXXZ
// Pick-any: ?Release@?$CDefPointer@$$CBVCInventoryDef@@@@QAEXXZ (home 0x00484FF9) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Pick-any: ??1?$CDefPointer@$$CBVCInventoryDef@@@@QAE@XZ (home 0x0048548B) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Pick-any: ??$_Construct@VCRGBColour@@V1@@std@@YIXPAVCRGBColour@@ABV1@@Z (home 0x0045BB8F) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0061AA80, 176 bytes, plain `ret`.
// Callees: CTCInventoryQuests::GetTestQuestsToDisplay(std::vector<CTestQuest>&) 0x0061A8A0, std::__destroy_aux<CTestQuest*> 0x004ABD90, free 0x00BFEA14.
// TU: Option S thin row: the unit of 0x0061A8A0 holds this function behind GetTestQuestsToDisplay, as in retail's tc_inventory_quests.obj.
#include "../src/compiled/00/61/CTCInventoryQuests_GetTestQuestsToDisplay_0061a8a0.cpp"
