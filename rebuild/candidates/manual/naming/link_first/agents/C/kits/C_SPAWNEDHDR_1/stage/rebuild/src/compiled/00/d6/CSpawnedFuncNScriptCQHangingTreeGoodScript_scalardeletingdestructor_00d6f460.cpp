// CSpawnedFunc<NScript::CQ_HangingTreeGoodScript>::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CSpawnedFunc (no members with destructors), i.e.
//   ~CSpawnedFuncBase, then free the thread object when bit 0 is set
// Leaf: ??_G?$CSpawnedFunc@VCQ_HangingTreeGoodScript@NScript@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D6F460, 30 bytes: push esi; mov esi,ecx; call ~CSpawnedFuncBase 0x00CDD4C0; test byte [esp+8],1; je;
//   push esi; call operator delete 0x00BFE9BC; add esp,4; mov eax,esi; pop esi; ret 4.
// Naming wave 33 (family sf): slot 0 of vtable 0x012D264C (no RTTI), the CSpawnedFunc<T> vtable the landed spawning rows of T store
//   (0x00D6F3C0 ?RegisterMain@CQ_HangingTreeGoodScript@NScript@@UAEXXZ; 0x00D76030 ?SpawnParty@CQ_HangingTreeGoodScript@NScript@@QAEXJAAVCScriptThing@@@Z); FableWin.pdb ??_G?$CSpawnedFunc@VCQ_HangingTreeGoodScript@NScript@@@@UAEPAXI@Z; FableWin.pdb ??1?$CSpawnedFunc@VCQ_HangingTreeGoodScript@NScript@@@@UAE@XZ.
//   Was a free __fastcall stand-in (catalog CVtable_012d264c::`scalar deleting destructor').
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
class CQ_HangingTreeGoodScript : public CScriptBase { };
}

CSpawnedFuncBase* MakeOne(const CCharString& name, unsigned long id, NScript::CQ_HangingTreeGoodScript* pclass, void (NScript::CQ_HangingTreeGoodScript::*func)())
{
    return new CSpawnedFunc<NScript::CQ_HangingTreeGoodScript>(name, id, pclass, func);
}
