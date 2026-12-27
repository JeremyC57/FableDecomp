// Leaf: ?Clone@CAnimFilterOf3Groups@@UBEPAVCAnimFilterBase@@XZ
// CAnimFilterOf3Groups::Clone() -- virtual: heap-copies the filter through its out-of-line three-group constructor.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073E2F0, length 42 bytes.
// Callees: operator new 0x00BFEA1A, CAnimFilterOf3Groups::CAnimFilterOf3Groups(const CCharString&, const CCharString&,
//          const CCharString&) 0x0073E0D0 (returns `this`, which Clone hands back directly).
// Layout (PDB, 0x1c bytes): vptr +0, Group1 +4, Group2 +8, Group3 +0xc, CRCs +0x10..+0x18.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CAnimFilterOf3Groups.h"

// Naming (N3 S1_LV2): Ego_r + FableWin ?Clone@CAnimFilterOf3Groups@@UBEPAVCAnimFilterBase@@XZ (const, the base-typed return of the virtual).
CAnimFilterBase* CAnimFilterOf3Groups::Clone() const
{
    return new CAnimFilterOf3Groups(Group1, Group2, Group3);
}
