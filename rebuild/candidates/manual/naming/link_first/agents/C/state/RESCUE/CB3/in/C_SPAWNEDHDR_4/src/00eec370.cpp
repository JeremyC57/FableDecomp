// CSpawnedFunc<NScript::CExpression_StealScript>::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CSpawnedFunc (no members with destructors), i.e.
//   ~CSpawnedFuncBase, then free the thread object when bit 0 is set
// Leaf: ??_G?$CSpawnedFunc@VCExpression_StealScript@NScript@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEC370, 30 bytes: push esi; mov esi,ecx; call ~CSpawnedFuncBase 0x00CDD4C0; test byte [esp+8],1; je;
//   push esi; call operator delete 0x00BFE9BC; add esp,4; mov eax,esi; pop esi; ret 4.
// Naming wave 33 (family sf): slot 0 of vtable 0x012F5714 (no RTTI), the CSpawnedFunc<T> vtable the landed spawning rows of T store
//   (0x00EEC2D0 ?RegisterMain@CExpression_StealScript@NScript@@UAEXXZ); FableWin.pdb ??_E?$CSpawnedFunc@VCExpression_StealScript@NScript@@@@UAEPAXI@Z; FableWin.pdb ??1?$CSpawnedFunc@VCExpression_StealScript@NScript@@@@UAE@XZ.
//   Was a free __fastcall stand-in (catalog CVtable_012f5714::`scalar deleting destructor').
// Shape: the compiler's deleting destructor is emitted with the vtable, in a TU that constructs the class: MakeOne is that construction (the
//   wave 29 CSpawnedFunc1 precedent 0x00CE6C10). The implicit ~CSpawnedFunc is expanded into it, the implicit ~CSpawnedFuncBase called out of line.
// Port (agent DEF63, run steal; PRIORITY beh71 nb1, the BEH70 run scripts form): the row-local NScript::CExpression_StealScript -> the shared
//   engine/CExpression_StealScript.h, add-only opt-in FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE (base CLevelScriptNoMasterBase, the first
//   LF_BCLASS in Ego_r.pdb and FableWin.pdb; the constructor in the class). Same bytes.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc.h"
#define FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE
#include "engine/CExpression_StealScript.h"

CSpawnedFuncBase* MakeOne(const CCharString& name, unsigned long id, NScript::CExpression_StealScript* pclass, void (NScript::CExpression_StealScript::*func)())
{
    return new CSpawnedFunc<NScript::CExpression_StealScript>(name, id, pclass, func);
}
