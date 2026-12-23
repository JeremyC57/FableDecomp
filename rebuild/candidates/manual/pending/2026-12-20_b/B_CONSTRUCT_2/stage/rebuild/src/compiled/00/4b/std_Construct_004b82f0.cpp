// std::_Construct<T, T>(T*, const T&), T = CQuestManager::CQuestCard -- STLport 4.6 _construct.h: null-tested placement copy of a quest card: two strings, a flag and a feat index
// Leaf: ??$_Construct@VCQuestCard@CQuestManager@@V12@@std@@YIXPAVCQuestCard@CQuestManager@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B82F0, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: quest-manager unit; the node value of list<CQuestManager::CQuestCard>.
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_REGIONLOCK
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CQuestManager.h"
#include "stlport/fable_containers.h"
typedef CQuestManager::CQuestCard Value;
template void __fastcall std::_Construct(Value*, const Value&);
