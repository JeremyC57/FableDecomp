// CTCPlot::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@CTCPlot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DCE3A, 29 bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x004DB433.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCPlot.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCPlot::Alloc(CThing& thing)
{
    return new CTCPlot(thing);
}
