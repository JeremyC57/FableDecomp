// CQuestManager::IsActiveQuestInRegion(const CRegion&) const -- true when one of the active quests has the region in its list
// Leaf: ?IsActiveQuestInRegion@CQuestManager@@QBE_NABVCRegion@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AFDD0, 72 bytes. Callee: std::__find 0x004B74E0, from the expanded ContainsRegion 0x004AFD80.
// The file of 0x004B01B0 holds the code: the functions of quest_manager.cpp that expand ContainsRegion stand there with it.
#include "../src/compiled/00/4b/CQuestManager_IsRegionValidInRegionLockingMode_004b01b0.cpp"
