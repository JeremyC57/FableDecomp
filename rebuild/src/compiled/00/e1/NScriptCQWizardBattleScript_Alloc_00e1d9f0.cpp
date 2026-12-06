// NScript::CQ_WizardBattleScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CQ_WizardBattleScript(data, game)
//   (operator new(0x80) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x00E1A800), returned as its CScriptBase
// Leaf: ?Alloc@CQ_WizardBattleScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E1D9F0, 40 bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push 0x80 ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call CQ_WizardBattleScript::CQ_WizardBattleScript ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CQ_WizardBattleScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (public static __fastcall). Constructor ??0CQ_WizardBattleScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb), the landed row 0x00E1A800.
// Model (EXTRA_RULES AUTH30 R2, the nf88 form): engine/CQ_WizardBattleScript.h with the add-only opt-in FABLE_RETAIL_CQ_WIZARDBATTLESCRIPT_ALLOC_DECLS, which defines Alloc in the class (and declares the
//   constructor where the header does not); preamble = the opt-ins and includes of the landed includer 0x00E1AD30 of the same header.
// Fidelity: scaffolding, not retail. CScriptInfoManager::RegisterScripts takes Alloc's address; the helper below does the same, so this TU emits the
//   in-class Alloc (a pick-any COMDAT, GOTCHAS nf88 / nf387).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_WIZARDBATTLESCRIPT_INITIALISEVARIABLES
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#define FABLE_RETAIL_CQ_WIZARDBATTLESCRIPT_ALLOC_DECLS
#include "engine/CQ_WizardBattleScript.h"
namespace {
typedef CScriptBase* (FABLE_FASTCALL *ScriptAllocFn)(CScriptDataBase*, CGameScriptInterfaceBase&);
ScriptAllocFn GetScriptAlloc() { return &NScript::CQ_WizardBattleScript::Alloc; }
}