// CSpawnedFunc<NScript::CGlobal_WatchForHeroDeathScript>::SuspendableProcess() -- the spawned script thread: call the bound `void (T::*)()` member on the stored object, then
//   set StopRunning
// Leaf: ?SuspendableProcess@?$CSpawnedFunc@VCGlobal_WatchForHeroDeathScript@NScript@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE8F40, 15 bytes: push esi; mov esi,ecx; mov ecx,[esi+38h] (PClass); call [esi+34h] (Func);
//   mov byte [esi+5],1 (StopRunning); pop esi; ret.
// Naming wave 35c: slot 4 of vtable 0x012F5484 (no RTTI), whose slot 0 0x00EE9080 is the landed CSpawnedFunc<NScript::CGlobal_WatchForHeroDeathScript>::`scalar deleting
//   destructor' (wave 33 / 29); FableWin.pdb ?SuspendableProcess@?$CSpawnedFunc@VCGlobal_WatchForHeroDeathScript@NScript@@@@UAEXXZ. The vtable dword is the only reference to 0x00EE8F40.
//   Was a stand-in (old file CSpawnedFuncNScriptCQRansomVictimChiefsHouseScript_SuspendableProcess_00ee8f40.cpp, Leaf SuspendableProcess).
// Shape: engine/CSpawnedFunc.h's in-class slot 4 body, emitted out of line by an explicit instantiation of the member; T is
//   complete with single inheritance, so Func is the 4-byte member pointer (`mov ecx,PClass ; call Func`).
// Port (agent DEF63, run watch; PRIORITY beh71 nb1, the BEH70 run scripts form): the row-local NScript::CGlobal_WatchForHeroDeathScript -> the NEW shared
//   engine/CGlobal_WatchForHeroDeathScript.h (base CLevelScriptNoMasterBase, the first LF_BCLASS in Ego_r.pdb and FableWin.pdb; the constructor in the class). Same bytes.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CGlobal_WatchForHeroDeathScript.h"

template void CSpawnedFunc<NScript::CGlobal_WatchForHeroDeathScript>::SuspendableProcess();
