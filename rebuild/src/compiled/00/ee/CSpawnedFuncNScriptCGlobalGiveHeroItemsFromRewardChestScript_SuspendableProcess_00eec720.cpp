// CSpawnedFunc<NScript::CGlobal_GiveHeroItemsFromRewardChestScript>::SuspendableProcess() -- the spawned script thread: call the bound `void (T::*)()` member on the stored object, then
//   set StopRunning
// Leaf: ?SuspendableProcess@?$CSpawnedFunc@VCGlobal_GiveHeroItemsFromRewardChestScript@NScript@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEC720, 15 bytes: push esi; mov esi,ecx; mov ecx,[esi+38h] (PClass); call [esi+34h] (Func);
//   mov byte [esi+5],1 (StopRunning); pop esi; ret.
// Naming wave 35c: slot 4 of vtable 0x012F5744 (no RTTI), whose slot 0 0x00EEC730 is the landed CSpawnedFunc<NScript::CGlobal_GiveHeroItemsFromRewardChestScript>::`scalar deleting
//   destructor' (wave 33 / 29); FableWin.pdb ?SuspendableProcess@?$CSpawnedFunc@VCGlobal_GiveHeroItemsFromRewardChestScript@NScript@@@@UAEXXZ. The vtable dword is the only reference to 0x00EEC720.
//   Was a stand-in (old file CSpawnedFuncNScriptCQRansomVictimChiefsHouseScript_SuspendableProcess_00eec720.cpp, Leaf SuspendableProcess).
// Shape: engine/CSpawnedFunc.h's in-class slot 4 body, emitted out of line by an explicit instantiation of the member; T is
//   complete with single inheritance, so Func is the 4-byte member pointer (`mov ecx,PClass ; call Func`).
// Port (agent DEF63, run givechest; PRIORITY beh71 nb1, the BEH70 run scripts form): the row-local NScript::CGlobal_GiveHeroItemsFromRewardChestScript -> the NEW shared
//   engine/CGlobal_GiveHeroItemsFromRewardChestScript.h (base CLevelScriptNoMasterBase, the first LF_BCLASS in Ego_r.pdb and FableWin.pdb; the constructor in the class). Same bytes.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CGlobal_GiveHeroItemsFromRewardChestScript.h"

template void CSpawnedFunc<NScript::CGlobal_GiveHeroItemsFromRewardChestScript>::SuspendableProcess();
