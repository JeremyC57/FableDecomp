// CSpawnedFunc2<NScript::CQ_BanditCampBossBattleScript, float, CCharString>::SuspendableProcess() -- run the spawned script call:
//   (PClass->*Func)(Par1, Par2) with a copy of the string argument, then mark the process stopped
// Leaf: ?SuspendableProcess@?$CSpawnedFunc2@VCQ_BanditCampBossBattleScript@NScript@@MVCCharString@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D0EBA0, 31 bytes, thiscall, plain `ret`; slot 4 of the no-RTTI vtable 0x012C9918 (cell 0x012C9928),
//   whose slot 0 is the landed ??_G of the same instantiation 0x00D0EDB0; int3 padding to 0x00D0EBC0.
// Identity: FableWin.pdb names the instantiation (its only CSpawnedFunc2 of CQ_BanditCampBossBattleScript is <.., float, CCharString>,
//   see the 0x00D0EDB0 row); the member is the shared template's slot 4. engine/CSpawnedFunc2.h already records this body
//   (Func +0x34, PClass +0x38, Par1 +0x3C, Par2 +0x40).
// Callees: CCharString(const CCharString&) 0x0099EC30 into the argument slot; the call is through the 4-byte member pointer.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc2.h"
namespace NScript { class __single_inheritance CQ_BanditCampBossBattleScript; }   // T: Func is a 4-byte member pointer (single inheritance)

template void CSpawnedFunc2<NScript::CQ_BanditCampBossBattleScript, float, CCharString>::SuspendableProcess();
