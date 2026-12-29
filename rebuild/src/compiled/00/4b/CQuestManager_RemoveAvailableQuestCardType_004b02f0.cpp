// CQuestManager::RemoveAvailableQuestCardType(const CCharString&) -- takes the quest cards with the definition name out of
//   AvailableQuestCardTypes (+0x58) and marks the quest cards for an update (+0x8f)
// public: void __thiscall CQuestManager::RemoveAvailableQuestCardType(class CCharString const &)
// Leaf: ?RemoveAvailableQuestCardType@CQuestManager@@QAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B02F0.
// Name: Ego_r.pdb and FableWin.pdb. The callee is std::list<CQuestManager::CQuestCard>::remove_if<CIsQuestCardWithDefName> @ 0x004B9250.
// Flags: none
// Thin row: the file of 0x004B1D30 has the body.
#include "../src/compiled/00/4b/CQuestManager_SetQuestAsCompleted_004b1d30.cpp"
