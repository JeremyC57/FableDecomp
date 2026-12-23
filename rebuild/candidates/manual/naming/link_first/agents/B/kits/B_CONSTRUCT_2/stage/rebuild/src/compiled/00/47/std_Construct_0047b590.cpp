// std::_Construct<T, T>(T*, const T&), T = CHeroLogBook::CQuestObjectiveDesc -- STLport 4.6 _construct.h: null-tested placement copy of a quest objective: id, description string, completed flag
// Leaf: ??$_Construct@VCQuestObjectiveDesc@CHeroLogBook@@V12@@std@@YIXPAVCQuestObjectiveDesc@CHeroLogBook@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047B590, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same class (0x0047B5F0, 0x0047B630).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CHeroLogBook.h"
#include "stlport/fable_containers.h"
typedef CHeroLogBook::CQuestObjectiveDesc Value;
template void __fastcall std::_Construct(Value*, const Value&);
