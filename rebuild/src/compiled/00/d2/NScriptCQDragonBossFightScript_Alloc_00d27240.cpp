// NScript::CQ_DragonBossFightScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CQ_DragonBossFightScript(data, game)
//   (operator new(0x98) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x00D25410), returned as its CScriptBase
// Leaf: ?Alloc@CQ_DragonBossFightScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D27240, 40 bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push 0x98 ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call CQ_DragonBossFightScript::CQ_DragonBossFightScript ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CQ_DragonBossFightScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (public static __fastcall). Constructor ??0CQ_DragonBossFightScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb), the landed row 0x00D25410.
// Model (EXTRA_RULES AUTH30 R2, the nf88 form): engine/CQ_DragonBossFightScript.h with the add-only opt-in FABLE_RETAIL_CQ_DRAGONBOSSFIGHTSCRIPT_ALLOC_DECLS, which defines Alloc in the class (and declares the
//   constructor where the header does not); preamble = the opt-ins and includes of the landed includer 0x00D259A0 of the same header, minus its
//   FABLE_RETAIL_DRAGON_ORIGINAL_TYPES, which declares the same ctor and Alloc (the opt-in says to define only one of the two).
// Fidelity: scaffolding, not retail. CScriptInfoManager::RegisterScripts takes Alloc's address; the helper below does the same, so this TU emits the
//   in-class Alloc (a pick-any COMDAT, GOTCHAS nf88 / nf387).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_DRAGON_STATE_BODY
#include "engine/fable_script_def_global.h"
#define FABLE_RETAIL_CQ_DRAGONBOSSFIGHTSCRIPT_ALLOC_DECLS
#include "engine/CQ_DragonBossFightScript.h"
namespace {
typedef CScriptBase* (FABLE_FASTCALL *ScriptAllocFn)(CScriptDataBase*, CGameScriptInterfaceBase&);
ScriptAllocFn GetScriptAlloc() { return &NScript::CQ_DragonBossFightScript::Alloc; }
}