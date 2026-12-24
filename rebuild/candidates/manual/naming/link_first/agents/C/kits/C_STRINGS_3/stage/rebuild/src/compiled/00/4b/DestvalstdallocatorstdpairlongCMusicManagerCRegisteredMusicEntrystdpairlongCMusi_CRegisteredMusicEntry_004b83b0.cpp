// std::_Destroy<CQuestManager::CQuestCard>(CQuestManager::CQuestCard*) -- destroy a quest card in place (STLport stl/_construct.h)
// Leaf: ??$_Destroy@VCQuestCard@CQuestManager@@@std@@YIXPAVCQuestCard@CQuestManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B83B0; no vftable store.
// Name: third of the chain ~T 0x004AF240, ??_G 0x004B7600; 0x004B82F0 beside it is _Construct of the same class.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_BOASTMADE
#define FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
#define FABLE_RETAIL_CQUESTMANAGER_FAILUREBOOKKEEP
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CQuestManager.h"

template void __fastcall std::_Destroy<CQuestManager::CQuestCard >(CQuestManager::CQuestCard*);
