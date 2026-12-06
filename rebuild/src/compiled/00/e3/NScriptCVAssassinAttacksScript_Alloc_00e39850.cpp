// NScript::CV_AssassinAttacksScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CV_AssassinAttacksScript(data, game)
//   (operator new(0xb8) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x00E376D0), returned as its CScriptBase
// Leaf: ?Alloc@CV_AssassinAttacksScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E39850, 40 bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push 0xb8 ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call CV_AssassinAttacksScript::CV_AssassinAttacksScript ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CV_AssassinAttacksScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (public static __fastcall). Constructor ??0CV_AssassinAttacksScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (FableWin.pdb (one PDB)), the landed row 0x00E376D0.
// Model (EXTRA_RULES AUTH30 R2, the nf88 form): engine/CV_AssassinAttacksScript.h with the add-only opt-in FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_ALLOC_DECLS, which defines Alloc in the class (and declares the
//   constructor where the header does not); preamble = the opt-ins and includes of the landed includer 0x00E38990 of the same header.
// Fidelity: scaffolding, not retail. CScriptInfoManager::RegisterScripts takes Alloc's address; the helper below does the same, so this TU emits the
//   in-class Alloc (a pick-any COMDAT, GOTCHAS nf88 / nf387).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CRGBColour.h"
#include "engine/CGameScriptInterfaceBase.h"
#define FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_ALLOC_DECLS
#include "engine/CV_AssassinAttacksScript.h"
namespace {
typedef CScriptBase* (FABLE_FASTCALL *ScriptAllocFn)(CScriptDataBase*, CGameScriptInterfaceBase&);
ScriptAllocFn GetScriptAlloc() { return &NScript::CV_AssassinAttacksScript::Alloc; }
}