// CSpawnedFunc<NScript::CPersonalScript_GlobalThingsScript>::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CSpawnedFunc (no members with destructors), i.e.
//   ~CSpawnedFuncBase, then free the thread object when bit 0 is set
// Leaf: ??_G?$CSpawnedFunc@VCPersonalScript_GlobalThingsScript@NScript@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE1230, 30 bytes: push esi; mov esi,ecx; call ~CSpawnedFuncBase 0x00CDD4C0; test byte [esp+8],1; je;
//   push esi; call operator delete 0x00BFE9BC; add esp,4; mov eax,esi; pop esi; ret 4.
// Naming wave 33 (family sf): slot 0 of vtable 0x012C30E0 (no RTTI), the CSpawnedFunc<T> vtable the landed spawning rows of T store
//   (0x00CDE380 ?RegisterMain@CPersonalScript_GlobalThingsScript@NScript@@UAEXXZ); FableWin.pdb ??_G?$CSpawnedFunc@VCPersonalScript_GlobalThingsScript@NScript@@@@UAEPAXI@Z; FableWin.pdb ??1?$CSpawnedFunc@VCPersonalScript_GlobalThingsScript@NScript@@@@UAE@XZ.
//   Was a free __fastcall stand-in (catalog CVtable_012c30e0::`scalar deleting destructor').
// Shape: the compiler's deleting destructor is emitted with the vtable, in a TU that constructs the class: MakeOne is that construction (the
//   wave 29 CSpawnedFunc1 precedent 0x00CE6C10). The implicit ~CSpawnedFunc is expanded into it, the implicit ~CSpawnedFuncBase called out of line.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc.h"
namespace NScript {
class CPersonalScript_GlobalThingsScript : public CScriptBase { };
}

CSpawnedFuncBase* MakeOne(const CCharString& name, unsigned long id, NScript::CPersonalScript_GlobalThingsScript* pclass, void (NScript::CPersonalScript_GlobalThingsScript::*func)())
{
    return new CSpawnedFunc<NScript::CPersonalScript_GlobalThingsScript>(name, id, pclass, func);
}
