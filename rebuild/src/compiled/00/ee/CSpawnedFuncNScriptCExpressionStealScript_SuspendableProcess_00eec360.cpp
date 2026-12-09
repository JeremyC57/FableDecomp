// CSpawnedFunc<NScript::CExpression_StealScript>::SuspendableProcess() -- the spawned script thread: call the bound `void (T::*)()` member on the stored object, then
//   set StopRunning
// Leaf: ?SuspendableProcess@?$CSpawnedFunc@VCExpression_StealScript@NScript@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEC360, 15 bytes: push esi; mov esi,ecx; mov ecx,[esi+38h] (PClass); call [esi+34h] (Func);
//   mov byte [esi+5],1 (StopRunning); pop esi; ret.
// Naming wave 35c: slot 4 of vtable 0x012F5714 (no RTTI), whose slot 0 0x00EEC370 is the landed CSpawnedFunc<NScript::CExpression_StealScript>::`scalar deleting
//   destructor' (wave 33 / 29); FableWin.pdb ?SuspendableProcess@?$CSpawnedFunc@VCExpression_StealScript@NScript@@@@UAEXXZ. The vtable dword is the only reference to 0x00EEC360.
//   Was a stand-in (old file CSpawnedFuncNScriptCQRansomVictimChiefsHouseScript_SuspendableProcess_00eec360.cpp, Leaf SuspendableProcess).
// Shape: engine/CSpawnedFunc.h's in-class slot 4 body, emitted out of line by an explicit instantiation of the member; T is
//   complete with single inheritance, so Func is the 4-byte member pointer (`mov ecx,PClass ; call Func`).
// Port (agent DEF63, run steal; PRIORITY beh71 nb1, the BEH70 run scripts form): the row-local NScript::CExpression_StealScript -> the shared
//   engine/CExpression_StealScript.h, add-only opt-in FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE (base CLevelScriptNoMasterBase, the first
//   LF_BCLASS in Ego_r.pdb and FableWin.pdb; the constructor in the class). Same bytes.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc.h"
#define FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE
#include "engine/CExpression_StealScript.h"

template void CSpawnedFunc<NScript::CExpression_StealScript>::SuspendableProcess();
