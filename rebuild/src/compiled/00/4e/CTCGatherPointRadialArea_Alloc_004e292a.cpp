// CTCGatherPointRadialArea::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@CTCGatherPointRadialArea@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E292A, 29 bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x004E0B23.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCGatherPointRadialArea.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCGatherPointRadialArea::Alloc(CThing& thing)
{
    return new CTCGatherPointRadialArea(thing);
}
