// CThingFilter_InRegion::operator()(const CThing& thing) const -- true when the region of the thing's current map (CWorldMap::GetRegionNumberMapIsIn) is RegionID
// Leaf: ??RCThingFilter_InRegion@@QBE_NABVCThing@@@Z
// NF535 (2026-11-30; NF533-2, R489-3): the parameter retyped `T*` -> `const T&` (operator() const) inside the row-local
//   filter model (the filter class has no engine header; DEBT); the self is now its Ego_r.pdb + FableWin.pdb spelling.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A7960, length 34 bytes (+ int3 padding).
// Callees: CWorldMap::GetRegionNumberMapIsIn @ 0x004FC190 (`__fastcall(long map)`).
// Layout: PDB CThingFilter_InRegion { CWorldMap* WorldMap; long RegionID; }; CThing::CurrentMapNumber is a short at
// retail +0x8E (PDB +0x9E less the retail CThing's 0x10 narrower head; `movsx ecx,word ptr [eax+8Eh]`).
// Shape: `return call == RegionID;` gives `sub eax,[esi+4] ; neg ; sbb ; inc`.
#include "engine/CThing.h"

class CWorldMap { public:
public:
    long GetRegionNumberMapIsIn(long) const;   // 0x004FC190
};

class CThingFilter_InRegion { public:
    CWorldMap* WorldMap;                            // +0x00
    long       RegionID;                            // +0x04
    bool operator()(const CThing& thing) const;
};

bool CThingFilter_InRegion::operator()(const CThing& thing) const
{
    return WorldMap->GetRegionNumberMapIsIn(thing.GetCurrentMapNumber()) == RegionID;
}