// NScript::CQ_OpeningGraveyardSecretPassageScript::CQ_OpeningGraveyardSecretPassageScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script ctor: script base and interface/data pair, vtable 0x012DA11C, the four hero_object strings
// Leaf: ??0CQ_OpeningGraveyardSecretPassageScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DC2570, length 59 bytes (+ int3 padding), `ret 8`.
// Identity: its only caller is the factory 0x00DCBFD0 (`push 74h ; call operator new`), registered at 0x00CD7156 under
//   "S_QOGSP"; the vtable 0x012DA11C holds Init 0x00DC25B0 and Main 0x00DC26B0 (manifest "CQ_SecretPassageScript::Init" /
//   "CGlobal_WatchForHeroDeathScript::Main" are propagated). Ego_r.pdb CQ_OpeningGraveyardSecretPassageScript is 0x88 bytes,
//   retail 0x74 = PDB - 0x14 like every quest script (the script base is 0x14 bytes smaller in retail).
// Label correction: the manifest's `_Pair_base<CCharString,C3DDummyObject>` is propagated.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CCharString::CCharString() @ 0x0099E4B0 (x4, hero_object).
// Layout (retail = PDB - 0x14): Game +0x40, Data +0x44 (the landed argument-carrying intermediate base), bools +0x48..+0x50,
//   SkeletonStuff[4] +0x51, MissionSucceeded/MissionFailed/DoorClosed +0x55..+0x57, hero_object[4] +0x58,
//   LieutenantAround +0x68, FriendliesKilled +0x6c, VisitorsAttacked +0x70.
// Shape: as the landed quest-script ctors (CQ_HangingTreeEvilScript 0x00D68F00): the two arguments are stored by the inlined
//   `__declspec(novtable)` intermediate base before the derived vtable store; the CCharString array has a constructor and no
//   destructor in this TU, so it is built with an inline counted loop (`mov ebx,4 ; ... ; dec ebx ; jne`); the plain bools and
//   the long are left uninitialised.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CTORS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_OpeningGraveyardSecretPassageScript.h"

NScript::CQ_OpeningGraveyardSecretPassageScript::CQ_OpeningGraveyardSecretPassageScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}