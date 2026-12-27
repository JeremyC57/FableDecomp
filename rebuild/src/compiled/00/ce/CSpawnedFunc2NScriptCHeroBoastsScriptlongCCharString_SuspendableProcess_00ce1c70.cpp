// CSpawnedFunc2<NScript::CHeroBoastsScript,long,CCharString>::SuspendableProcess() -- run the spawned call: invoke the bound member callback with the stored long and a copy of the stored string, then flag the process to stop
// Leaf: ?SuspendableProcess@?$CSpawnedFunc2@VCHeroBoastsScript@NScript@@JVCCharString@@@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE1C70, 31 bytes, `__fastcall`, `ret`; vtable slot at 0x012C36C8. FableWin.pdb
//   ?SuspendableProcess@?$CSpawnedFunc2@VCHeroBoastsScript@NScript@@JVCCharString@@@@UAEXXZ.
// Callees: CCharString(const CCharString&) 0x0099EC30 for Par2 (pushed first, right to left), then Par1 and the member-pointer call.
// Layout: Ego_r.pdb CSpawnedFunc2<CHeroBoastsScript,long,CCharString> 0x44: Func +0x34, PClass +0x38, Par1 +0x3C, Par2 +0x40;
//   StopRunning +0x05.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc2.h"
namespace NScript {
class CHeroBoastsScript : public CScriptBase { };
}

template void CSpawnedFunc2<NScript::CHeroBoastsScript, long, CCharString>::SuspendableProcess();
