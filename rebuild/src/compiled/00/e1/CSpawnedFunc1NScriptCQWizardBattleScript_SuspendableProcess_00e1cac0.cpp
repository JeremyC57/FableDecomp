// CSpawnedFunc1<NScript::CQ_WizardBattleScript,CScriptThing &>::SuspendableProcess() -- the spawned script thread: call the bound `void (T::*)(CScriptThing&)` member on the stored object
//   with the stored reference Par1, then set StopRunning
// Leaf: ?SuspendableProcess@?$CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@AAVCScriptThing@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E1CAC0, 19 bytes: slot 4 of vtable 0x012E11CC (no RTTI), whose slot 0 is 0x00E1CD20; the landed
//   CQ_WizardBattleScript::PhaseTwo 0x00E1C580 stores the table. Name: FableWin.pdb.
// Shape: engine/CSpawnedFunc1.h's in-class slot 4 body, emitted out of line by an explicit instantiation of the member; T is
//   complete with single inheritance, so Func is the 4-byte member pointer (`mov ecx,PClass ; call Func`).
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#include "engine/CScriptThing.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CQ_WizardBattleScript.h"

template void CSpawnedFunc1<NScript::CQ_WizardBattleScript, CScriptThing&>::SuspendableProcess();
