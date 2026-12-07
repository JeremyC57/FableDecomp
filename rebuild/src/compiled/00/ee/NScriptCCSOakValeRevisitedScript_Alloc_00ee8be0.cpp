// NScript::CCS_OakValeRevisitedScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CCS_OakValeRevisitedScript(data, game)
//   (operator new(0xdc) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x00EE8100), returned as its CScriptBase
// Leaf: ?Alloc@CCS_OakValeRevisitedScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE8BE0, 40 bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push 0xdc ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call CCS_OakValeRevisitedScript::CCS_OakValeRevisitedScript ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCS_OakValeRevisitedScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (public static __fastcall). Constructor ??0CCS_OakValeRevisitedScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb), the landed row 0x00EE8100.
// Model: engine/CCS_OakValeRevisitedScript.h already declares Alloc out of line at class level with the constructor, so the row defines Alloc out of line (no in-class COMDAT);
//   preamble = the opt-ins and includes of a landed includer of the same header.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_CCS_OAKVALEREVISITEDSCRIPT_OAKVALEFLAG_MAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CCS_OakValeRevisitedScript.h"
CScriptBase* FABLE_FASTCALL NScript::CCS_OakValeRevisitedScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CCS_OakValeRevisitedScript(data, game);
}