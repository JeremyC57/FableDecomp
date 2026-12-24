// CTCObstacle::OnKill() -- the thing is killed: delete the steering agent and the navigator interface, if there is an agent
// Leaf: ?OnKill@CTCObstacle@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D959D, 50 bytes, thiscall, slot 14 of the class table 0x0123E28C (RTTI .?AVCTCObstacle@@).
// Name: Ego_r.pdb and FableWin.pdb. Members SteeringAgent +0x0C and PInterface +0x10: Ego_r.pdb.
// Callees: ~CSteeringAgent 0x00A1C950, operator delete 0x00BFE9BC, and slot 23 of PInterface with argument 1, which is the destructor of
//   CObstacleNavigatorExternalInterface (`delete` of a pointer to a class with a virtual destructor).
// Shape: a size-optimised unit (`pop ecx`, `and dword ptr [..],0`).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSTEERINGAGENT_DTOR_DECL
#include "engine/CTCObstacle.h"
#include "engine/CSteeringAgent.h"
#include "engine/CObstacleNavigatorExternalInterface.h"

void CTCObstacle::OnKill()
{
    if (SteeringAgent) {
        delete SteeringAgent;
        delete PInterface;
        SteeringAgent = 0;
        PInterface = 0;
    }
}
