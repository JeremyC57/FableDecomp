// CSpawnedFunc<NScript::CExpression_PickpocketScript>::SuspendableProcess() -- the spawned script thread: call the bound `void (T::*)()` member on the stored object, then
//   set StopRunning
// Leaf: ?SuspendableProcess@?$CSpawnedFunc@VCExpression_PickpocketScript@NScript@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEB700, 15 bytes: push esi; mov esi,ecx; mov ecx,[esi+38h] (PClass); call [esi+34h] (Func);
//   mov byte [esi+5],1 (StopRunning); pop esi; ret.
// Naming wave 35c: slot 4 of vtable 0x012F56B4 (no RTTI), whose slot 0 0x00EEB710 is the landed CSpawnedFunc<NScript::CExpression_PickpocketScript>::`scalar deleting
//   destructor' (wave 33 / 29); FableWin.pdb ?SuspendableProcess@?$CSpawnedFunc@VCExpression_PickpocketScript@NScript@@@@UAEXXZ. The vtable dword is the only reference to 0x00EEB700.
//   Was a stand-in (old file CSpawnedFuncNScriptCQRansomVictimChiefsHouseScript_SuspendableProcess_00eeb700.cpp, Leaf SuspendableProcess).
// Shape: engine/CSpawnedFunc.h's in-class slot 4 body, emitted out of line by an explicit instantiation of the member; T is
//   complete with single inheritance, so Func is the 4-byte member pointer (`mov ecx,PClass ; call Func`).
// Port (agent BEH70, run scripts; PRIORITY beh69 headers): the row-local NScript::CExpression_PickpocketScript -> the shared
//   engine/CExpression_PickpocketScript.h, add-only opt-in FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE (base CLevelScriptNoMasterBase in
//   Ego_r.pdb and FableWin.pdb, the constructor in the class). Same bytes.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc.h"
#define FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE
#include "engine/CExpression_PickpocketScript.h"

template void CSpawnedFunc<NScript::CExpression_PickpocketScript>::SuspendableProcess();
