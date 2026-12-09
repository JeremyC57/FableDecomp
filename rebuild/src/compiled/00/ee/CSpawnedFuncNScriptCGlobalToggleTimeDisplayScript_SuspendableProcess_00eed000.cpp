// CSpawnedFunc<NScript::CGlobal_ToggleTimeDisplayScript>::SuspendableProcess() -- the spawned script thread: call the bound `void (T::*)()` member on the stored object, then
//   set StopRunning
// Leaf: ?SuspendableProcess@?$CSpawnedFunc@VCGlobal_ToggleTimeDisplayScript@NScript@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EED000, 15 bytes: push esi; mov esi,ecx; mov ecx,[esi+38h] (PClass); call [esi+34h] (Func);
//   mov byte [esi+5],1 (StopRunning); pop esi; ret.
// Naming wave 35c: slot 4 of vtable 0x012F57B4 (no RTTI), whose slot 0 0x00EED010 is the landed CSpawnedFunc<NScript::CGlobal_ToggleTimeDisplayScript>::`scalar deleting
//   destructor' (wave 33 / 29); FableWin.pdb ?SuspendableProcess@?$CSpawnedFunc@VCGlobal_ToggleTimeDisplayScript@NScript@@@@UAEXXZ. The vtable dword is the only reference to 0x00EED000.
//   Was a stand-in (old file CSpawnedFuncNScriptCQRansomVictimChiefsHouseScript_SuspendableProcess_00eed000.cpp, Leaf SuspendableProcess).
// Shape: engine/CSpawnedFunc.h's in-class slot 4 body, emitted out of line by an explicit instantiation of the member; T is
//   complete with single inheritance, so Func is the 4-byte member pointer (`mov ecx,PClass ; call Func`).
// Port (agent BEH70, run scripts; PRIORITY beh69 headers): the row-local NScript::CGlobal_ToggleTimeDisplayScript -> the new shared
//   engine/CGlobal_ToggleTimeDisplayScript.h (base CLevelScriptNoMasterBase in Ego_r.pdb and FableWin.pdb; Game +0x40, TimeDisplayActive +0x44,
//   sizeof 0x48). Same bytes.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CGlobal_ToggleTimeDisplayScript.h"

template void CSpawnedFunc<NScript::CGlobal_ToggleTimeDisplayScript>::SuspendableProcess();
