// CTCHitOnCollision::Alloc(CThing&) -- the factory of the component: a new CTCHitOnCollision for the owner
// Leaf: ?Alloc@CTCHitOnCollision@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D56F3, 29 bytes. Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb (a static member); 0x004EE23F stores its address.
// Callees: operator new 0x00BFEA1A, CTCHitOnCollision::CTCHitOnCollision(CThing&) 0x007C81B0, which is private: only a member can call it.
#include "fable_compiler.h"
#pragma optimize("s",on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_VT_CTCHITONCOLLISION
#define FABLE_RETAIL_CTCHITONCOLLISION_ALLOC
#include "engine/CTCHitOnCollision.h"

CTCBase* FABLE_FASTCALL CTCHitOnCollision::Alloc(CThing& owner)
{
    return new CTCHitOnCollision(owner);
}
