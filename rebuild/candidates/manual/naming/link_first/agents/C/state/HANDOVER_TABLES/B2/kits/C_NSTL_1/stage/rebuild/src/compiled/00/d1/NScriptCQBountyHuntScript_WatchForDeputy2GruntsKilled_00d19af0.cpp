// NScript::CQ_BountyHuntScript::WatchForDeputy2GruntsKilled() -- script thread: collect the BH_GangGruntSpawn things, wait until all are dead (stopping when the thread is terminated) and set AllDeputy2GruntsKilled
// Leaf: ?WatchForDeputy2GruntsKilled@CQ_BountyHuntScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00d19af0, 214 bytes, thiscall, plain `ret`.
// Identity (proven): its only reference is the functor store at 0x00D193AC (thread "WatchForDeputy2GruntsKilled"), the spawned-function registration of that thread name; Ego_r.pdb ?WatchForDeputy2GruntsKilled@CQ_BountyHuntScript@NScript@@QAEXXZ; the flag it sets is Ego_r.pdb CQ_BountyHuntScript::AllDeputy2GruntsKilled (PDB +0x72, retail +0x5e with the script base 0x14 smaller).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0 / ~CCharString
//   0x0099EAE0, AreAllThingsInVectorDead (__fastcall) 0x00CBED00, std::vector<CScriptThing>::~vector 0x008AC970 (called at the
//   normal end), CScriptThing's virtual destructor (slot 0) and free 0x00BFEA14 where the vector's destructor is expanded; through
//   the game script interface (Game +0x40): GetAllThingsWithScriptName (slot 75, +0x12c), NewScriptFrame (slot 7, +0x1c).
//   Literal "BH_GangGruntSpawn" 0x012CA46C.
// Shape: the vector is a plain local of the shared std::vector. The compiler itself expands ~vector at the return inside the wait loop
//   and calls 0x008AC970 at the end; no inline control is needed.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_GANGDEPUTY2
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_BountyHuntScript.h"

bool FABLE_FASTCALL AreAllThingsInVectorDead(const std::vector<CScriptThing>& things);   // 0x00CBED00

void NScript::CQ_BountyHuntScript::WatchForDeputy2GruntsKilled()
{
    std::vector<CScriptThing> things;
    Game->GetAllThingsWithScriptName("BH_GangGruntSpawn", things);
    while (!AreAllThingsInVectorDead(things)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    AllDeputy2GruntsKilled = true;
}
