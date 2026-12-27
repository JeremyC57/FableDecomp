// CSpawnedFunc1<NScript::CHeroBoastsScript,CCharString>::SuspendableProcess() -- run the spawned call: invoke the bound member callback with a copy of the stored string argument, then flag the process to stop
// Leaf: ?SuspendableProcess@?$CSpawnedFunc1@VCHeroBoastsScript@NScript@@VCCharString@@@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE3D70, 27 bytes, `__fastcall`, `ret`; vtable slot at 0x012C3B98. FableWin.pdb
//   ?SuspendableProcess@?$CSpawnedFunc1@VCHeroBoastsScript@NScript@@VCCharString@@@@UAEXXZ.
// Callees: CCharString(const CCharString&) 0x0099EC30 (the by-value argument built in its stack slot: `push ecx ; mov ecx,esp`),
//   then `(PClass->*Func)(Par1)` through the stored pointer (`mov ecx,[esi+38h] ; call [esi+34h]`).
// Layout: Ego_r.pdb CSpawnedFunc1<CHeroBoastsScript,CCharString> 0x40: Func +0x34, PClass +0x38, Par1 +0x3C; StopRunning +0x05 is the
//   CASuspendableProcess flag.
// Shape: T must be a complete single-inheritance class for the 4-byte member pointer; CCharString needs its user copy ctor.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc1.h"
namespace NScript {
class CHeroBoastsScript : public CScriptBase { };
}

template void CSpawnedFunc1<NScript::CHeroBoastsScript, CCharString>::SuspendableProcess();
