// CTCDiceGame::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@CTCDiceGame@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DCE1D, 29 bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x004DB3DB.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCDiceGame.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCDiceGame::Alloc(CThing& thing)
{
    return new CTCDiceGame(thing);
}
