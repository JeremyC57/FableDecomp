// CQ_BountyHuntScript::WatchForLeaderChargeGruntsKilled() -- collect every BH_GangGruntSpawn thing, wait until they are all dead, then (unless the thread is terminating) record AllLeaderChargeGruntsKilled
// Leaf: ?WatchForLeaderChargeGruntsKilled@CQ_BountyHuntScript@NScript@@QAEXXZ
// Naming NF194 (2026-11-20, q6505): the method is Ego_r.pdb 0x00D1C9D0 / FableWin.pdb 0x036C2FA0 WatchForLeaderChargeGruntsKilled (5th of the
//   WatchFor*GruntsKilled family; no WatchForAllLeader* exists), the spelling engine/CQ_BountyHuntScript.h declares at 0x00D1CAC0 and
//   CBH_GangLeader::Main 0x00D1B200 binds.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D1CAC0, length 214 bytes.
// Identity: the catalog label CV_AmbushScamScript::WatchForAllAmbushersDead is propagated from the twin 0x00D1C9E0
// (same body, flag +0x5f). Both are spawned (function pointer stored at +0x34 of a spawned-function object, vtable
// 0x012C9EDC) from the bounty-hunt quest code at 0x00D1BEB9 / 0x00D1C665, and the flags fit Ego_r.pdb
// CQ_BountyHuntScript - 0x14: AllLeaderGruntsKilled +0x5f (the twin), AllLeaderChargeGruntsKilled +0x60 (this one).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0 / ~CCharString
//   0x0099EAE0, AreAllThingsInVectorDead (__fastcall) 0x00CBED00, std::vector<CScriptThing>::~vector 0x008AC970 (called at the
//   normal end), CScriptThing's virtual destructor (slot 0) and free 0x00BFEA14 where the vector's destructor is expanded; through
//   the game script interface (Game +0x40): GetAllThingsWithScriptName (slot 75, +0x12c), NewScriptFrame (slot 7, +0x1c).
//   Literal "BH_GangGruntSpawn" 0x012CA46C.
// Shape: the vector is a plain local of the shared std::vector. The compiler itself expands ~vector at the return inside the wait loop
//   and calls 0x008AC970 at the end; no inline control is needed.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_GANGLEADER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_BountyHuntScript.h"

bool FABLE_FASTCALL AreAllThingsInVectorDead(const std::vector<CScriptThing>& things);   // 0x00CBED00

void NScript::CQ_BountyHuntScript::WatchForLeaderChargeGruntsKilled()
{
    std::vector<CScriptThing> grunts;
    Game->GetAllThingsWithScriptName("BH_GangGruntSpawn", grunts);
    while (!AreAllThingsInVectorDead(grunts)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    AllLeaderChargeGruntsKilled = true;
}
