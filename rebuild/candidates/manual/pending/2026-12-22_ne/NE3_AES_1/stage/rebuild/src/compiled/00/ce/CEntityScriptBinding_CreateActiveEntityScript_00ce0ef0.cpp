// CEntityScriptBinding<NScript::CPersonalScript_GlobalThingsScript>::CreateActiveEntityScript(const CScriptThing& thing, unsigned __int64 uid) -- start an entity script for a newly bound entity: with a class allocator, allocate the entity script object, Init() it and wrap it in a new CActiveEntityScript; otherwise wrap the parent's member function
// Leaf: ?CreateActiveEntityScript@?$CEntityScriptBinding@VCPersonalScript_GlobalThingsScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 + FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY: this unit's ??_G expands the implicit ~CActiveEntityScriptBase (Entity +0x48, PEntityScript +0x34, call ~CSpawnedFuncBase 0x00CDD4C0) as retail does;
//   the flag and value of the 85 landed siblings (NF424 round 4; measured there: 17 to 19 fail, 20 to 40 match). It stands for an unidentified build setting of the script units.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE0EF0, thiscall, `ret 10h` (hidden result, thing, 64-bit uid).
// Identity: the body stores 0x012C3578, the table of CActiveEntityScript<NScript::CPersonalScript_GlobalThingsScript>: its slot 4 0x00CE11B0 is that class's SuspendableProcess. Ego_r.pdb and FableWin.pdb name the function.
// Callees: ~CCountedPointer<CEntityScriptBase> 0x00CE1000, operator new 0x00BFEA1A (0x60 bytes), CActiveEntityScriptBase constructor 0x00CE1110, CCountedPointer<CEntityScriptBase>::ShareData
//   0x00CE1040, CCountedPointer<CActiveEntityScriptBase>(CActiveEntityScriptBase*) 0x00CE10B0; the allocator at +0x10 and the entity script's Init (slot 2).
// Model: the shared retail headers (the row's own copies of these classes are gone).
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#include "fable_compiler.h"
#include "fable_string.h"
// CCountedPointer<T>: the (T*) constructor 0x00CE10B0 and ShareData 0x00CE1040 are called out of line (declaration only); so is the destructor 0x00CE1000 (with a visible body
//   VC7.1 exchanges the two frame slots of the allocator result and the named copy; the other scripts have it visible).
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_SHAREDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CActiveEntityScript.h"
class CGameScriptInterfaceBase;
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBinding.h"
#include "engine/CPersonalScript_GlobalThingsScript.h"
#include "engine/CQ_SunnyvaleMasterData.h"

template <class T>
CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<T>::CreateActiveEntityScript(const CScriptThing& thing, unsigned __int64 uid)
{
    if (ClassAllocValid) {
        CCountedPointer<CEntityScriptBase> script(ClassAllocFunc(*PParentScript, PParentScript->MasterScriptData, thing));
        script->Init();
        return CCountedPointer<CActiveEntityScriptBase>(new CActiveEntityScript<T>(thing, uid, PParentScript, script, Flags));
    }
    return CCountedPointer<CActiveEntityScriptBase>(new CActiveEntityScript<T>(thing, uid, PParentScript, Func, Flags));
}
template class CEntityScriptBinding<NScript::CPersonalScript_GlobalThingsScript>;
