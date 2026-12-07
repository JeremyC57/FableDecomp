// NScript::CQ_OrchardFarmRaidScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CQ_OrchardFarmRaidScript(data, game)
//   (operator new(0x10c) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x00DCC040), returned as its CScriptBase
// Leaf: ?Alloc@CQ_OrchardFarmRaidScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DD1EF0, 40 bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push 0x10c ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call CQ_OrchardFarmRaidScript::CQ_OrchardFarmRaidScript ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CQ_OrchardFarmRaidScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (public static __fastcall). Constructor ??0CQ_OrchardFarmRaidScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb), the landed row 0x00DCC040.
// Model: engine/CQ_OrchardFarmRaidScript.h already declares Alloc out of line at class level (the constructor through the add-only opt-in FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTOR_DECL), so the row defines Alloc out of line (no in-class COMDAT);
//   preamble = the opt-ins and includes of a landed includer of the same header.
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTEAMSPAWN_MAIN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTOR_DECL
#include "engine/CQ_OrchardFarmRaidScript.h"
CScriptBase* FABLE_FASTCALL NScript::CQ_OrchardFarmRaidScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_OrchardFarmRaidScript(data, game);
}