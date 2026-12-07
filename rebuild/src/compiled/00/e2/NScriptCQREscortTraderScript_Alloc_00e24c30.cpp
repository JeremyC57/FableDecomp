// NScript::CQR_EscortTraderScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CQR_EscortTraderScript(data, game)
//   (operator new(0x120) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x00E1DB00), returned as its CScriptBase
// Leaf: ?Alloc@CQR_EscortTraderScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E24C30, 40 bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push 0x120 ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call CQR_EscortTraderScript::CQR_EscortTraderScript ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CQR_EscortTraderScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (public static __fastcall). Constructor ??0CQR_EscortTraderScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb), the landed row 0x00E1DB00.
// Model: engine/NScript_CQR_EscortTraderScript.h already declares Alloc out of line and the constructor at class level (no opt-in), so the row defines Alloc out of line;
//   preamble = the opt-ins and includes of the landed includer 0x00E1FEB0 of the same header.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_STLPORT_HTTP
#define FABLE_STLPORT_CONSTRUCTORS
#include "engine/NScript_CQR_EscortTraderScript.h"
CScriptBase* FABLE_FASTCALL NScript::CQR_EscortTraderScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQR_EscortTraderScript(data, game);
}