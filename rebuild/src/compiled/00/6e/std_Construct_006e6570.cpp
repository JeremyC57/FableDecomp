// std::_Construct<T, T>(T*, const T&), T = CScriptConversation::CConversationLine -- STLport 4.6 _construct.h: null-tested placement copy of a conversation line: speaker, listener, line string, subtitle flag
// Leaf: ??$_Construct@VCConversationLine@CScriptConversation@@V12@@std@@YIXPAVCConversationLine@CScriptConversation@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E6570, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same record (0x006E65A0, 0x006E65F0).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CScriptConversation.h"
#include "stlport/fable_containers.h"
typedef CScriptConversation::CConversationLine Value;
template void __fastcall std::_Construct(Value*, const Value&);
