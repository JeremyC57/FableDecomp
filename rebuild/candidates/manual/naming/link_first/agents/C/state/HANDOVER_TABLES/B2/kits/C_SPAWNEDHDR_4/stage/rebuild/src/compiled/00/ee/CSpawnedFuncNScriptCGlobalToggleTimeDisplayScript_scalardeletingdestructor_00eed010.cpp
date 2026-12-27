// CSpawnedFunc<NScript::CGlobal_ToggleTimeDisplayScript>::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CSpawnedFunc (no members with destructors), i.e.
//   ~CSpawnedFuncBase, then free the thread object when bit 0 is set
// Leaf: ??_G?$CSpawnedFunc@VCGlobal_ToggleTimeDisplayScript@NScript@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EED010, 30 bytes: push esi; mov esi,ecx; call ~CSpawnedFuncBase 0x00CDD4C0; test byte [esp+8],1; je;
//   push esi; call operator delete 0x00BFE9BC; add esp,4; mov eax,esi; pop esi; ret 4.
// Naming wave 33 (family sf): slot 0 of vtable 0x012F57B4 (no RTTI), the CSpawnedFunc<T> vtable the landed spawning rows of T store
//   (0x00EECF70 ?RegisterMain@CGlobal_ToggleTimeDisplayScript@NScript@@UAEXXZ); FableWin.pdb ??_G?$CSpawnedFunc@VCGlobal_ToggleTimeDisplayScript@NScript@@@@UAEPAXI@Z; FableWin.pdb ??1?$CSpawnedFunc@VCGlobal_ToggleTimeDisplayScript@NScript@@@@UAE@XZ.
//   Was a free __fastcall stand-in (catalog CVtable_012f57b4::`scalar deleting destructor').
// Shape: the compiler's deleting destructor is emitted with the vtable, in a TU that constructs the class: MakeOne is that construction (the
//   wave 29 CSpawnedFunc1 precedent 0x00CE6C10). The implicit ~CSpawnedFunc is expanded into it, the implicit ~CSpawnedFuncBase called out of line.
// Port (agent BEH70, run scripts; PRIORITY beh69 headers): the row-local NScript::CGlobal_ToggleTimeDisplayScript -> the new shared
//   engine/CGlobal_ToggleTimeDisplayScript.h (base CLevelScriptNoMasterBase in Ego_r.pdb and FableWin.pdb; Game +0x40, TimeDisplayActive +0x44,
//   sizeof 0x48). Same bytes.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CGlobal_ToggleTimeDisplayScript.h"

CSpawnedFuncBase* MakeOne(const CCharString& name, unsigned long id, NScript::CGlobal_ToggleTimeDisplayScript* pclass, void (NScript::CGlobal_ToggleTimeDisplayScript::*func)())
{
    return new CSpawnedFunc<NScript::CGlobal_ToggleTimeDisplayScript>(name, id, pclass, func);
}
