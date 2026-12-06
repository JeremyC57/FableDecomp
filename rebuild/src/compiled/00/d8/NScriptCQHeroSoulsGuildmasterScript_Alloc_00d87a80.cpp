// NScript::CQ_HeroSoulsGuildmasterScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CQ_HeroSoulsGuildmasterScript(data, game)
//   (operator new(0x64) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x00D84B50), returned as its CScriptBase
// Leaf: ?Alloc@CQ_HeroSoulsGuildmasterScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D87A80, 37 bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push 0x64 ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call CQ_HeroSoulsGuildmasterScript::CQ_HeroSoulsGuildmasterScript ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CQ_HeroSoulsGuildmasterScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (public static __fastcall). Constructor ??0CQ_HeroSoulsGuildmasterScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb), the landed row 0x00D84B50.
// Model (EXTRA_RULES AUTH30 R2, the nf88 form): engine/CQ_HeroSoulsGuildmasterScript.h with the add-only opt-in FABLE_RETAIL_CQ_HEROSOULSGUILDMASTERSCRIPT_ALLOC_DECLS, which defines Alloc in the class (and declares the
//   constructor where the header does not); preamble = the opt-ins and includes of the landed includer 0x00D84D60 of the same header.
// Fidelity: scaffolding, not retail. CScriptInfoManager::RegisterScripts takes Alloc's address; the helper below does the same, so this TU emits the
//   in-class Alloc (a pick-any COMDAT, GOTCHAS nf88 / nf387).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CQ_HEROSOULSGUILDMASTERSCRIPT_ALLOC_DECLS
#include "engine/CQ_HeroSoulsGuildmasterScript.h"
namespace {
typedef CScriptBase* (FABLE_FASTCALL *ScriptAllocFn)(CScriptDataBase*, CGameScriptInterfaceBase&);
ScriptAllocFn GetScriptAlloc() { return &NScript::CQ_HeroSoulsGuildmasterScript::Alloc; }
}