// NScript::CV_AmbushScamScript::WatchForAllAmbushersDead() -- script thread: collect the AS_Ambusher things, wait until all are dead (stopping when the thread is terminated) and set AllAmbushersDead
// Leaf: ?WatchForAllAmbushersDead@CV_AmbushScamScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00e2fc50, 214 bytes, thiscall, plain `ret`.
// Identity (proven): its only reference is the functor store at 0x00E2F97A (thread "WatchForAllAmbushersDead"), the spawned-function registration of that thread name; Ego_r.pdb ?WatchForAllAmbushersDead@CV_AmbushScamScript@NScript@@QAEXXZ; the flag it sets is Ego_r.pdb CV_AmbushScamScript::AllAmbushersDead (PDB +0x75, retail +0x61 with the script base 0x14 smaller).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0 / ~CCharString
//   0x0099EAE0, AreAllThingsInVectorDead (__fastcall) 0x00CBED00, std::vector<CScriptThing>::~vector 0x008AC970 (called at the
//   normal end), CScriptThing's virtual destructor (slot 0) and free 0x00BFEA14 where the vector's destructor is expanded; through
//   the game script interface (Game +0x40): GetAllThingsWithScriptName (slot 75, +0x12c), NewScriptFrame (slot 7, +0x1c).
//   Literal "AS_Ambusher" 0x012E2828.
// Shape: the vector is a plain local of the shared std::vector. The compiler itself expands ~vector at the return inside the wait loop
//   and calls 0x008AC970 at the end; no inline control is needed.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_AmbushScamScript.h"

bool FABLE_FASTCALL AreAllThingsInVectorDead(const std::vector<CScriptThing>& things);   // 0x00CBED00

void NScript::CV_AmbushScamScript::WatchForAllAmbushersDead()
{
    std::vector<CScriptThing> things;
    Game->GetAllThingsWithScriptName("AS_Ambusher", things);
    while (!AreAllThingsInVectorDead(things)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    AllAmbushersDead = true;
}
