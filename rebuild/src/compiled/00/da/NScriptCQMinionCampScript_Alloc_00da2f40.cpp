// NScript::CQ_MinionCampScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CQ_MinionCampScript(data, game)
//   (operator new(0xac) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x00D9E210), returned as its CScriptBase
// Leaf: ?Alloc@CQ_MinionCampScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DA2F40, 40 bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push 0xac ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call CQ_MinionCampScript::CQ_MinionCampScript ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CQ_MinionCampScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (public static __fastcall). Constructor ??0CQ_MinionCampScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb), the landed row 0x00D9E210.
// Model (EXTRA_RULES AUTH30 R2, the nf88 form): engine/CQ_MinionCampScript.h with the add-only opt-in FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_ALLOC_DECLS, which defines Alloc in the class (and declares the
//   constructor where the header does not); preamble = the opt-ins and includes of the landed includer 0x00DA2610 of the same header.
// Fidelity: scaffolding, not retail. CScriptInfoManager::RegisterScripts takes Alloc's address; the helper below does the same, so this TU emits the
//   in-class Alloc (a pick-any COMDAT, GOTCHAS nf88 / nf387).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_ALLOC_DECLS
#include "engine/CQ_MinionCampScript.h"
namespace {
typedef CScriptBase* (FABLE_FASTCALL *ScriptAllocFn)(CScriptDataBase*, CGameScriptInterfaceBase&);
ScriptAllocFn GetScriptAlloc() { return &NScript::CQ_MinionCampScript::Alloc; }
}