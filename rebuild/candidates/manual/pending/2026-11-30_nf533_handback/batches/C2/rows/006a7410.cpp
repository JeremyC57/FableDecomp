// Byte-exact reconstruction of CThingFilter_MinAllowedRadius::operator()
// Leaf: ??RCThingFilter_MinAllowedRadius@@QBE_NABVCThing@@@Z
// retail 0x006a7410  bool __fastcall (self /*ecx*/, CThing* thing /*[esp+4]*/)

struct CTCPhysicsBase {
    char pad[0x34];
    float radius;      // +0x34
};

#include "engine/CThing.h"

// NF533 (2026-11-30): the row-local filter class ported onto engine/CThingFilter_MinAllowedRadius.h (Ego_r / FableWin
//   ??RCThingFilter_MinAllowedRadius@@QBE_NABVCThing@@@Z; MinRadius +0x00).
#include "engine/CThingFilter_MinAllowedRadius.h"

// Real member -> genuine thiscall: this in ecx, thing on stack at [esp+4].
bool CThingFilter_MinAllowedRadius::operator()(const CThing& thing) const
{
    return thing.GetPhysicsTC()->radius > this->MinRadius;
}