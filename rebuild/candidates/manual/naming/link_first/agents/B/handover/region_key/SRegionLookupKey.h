#ifndef FABLE_LIBPK_SREGIONLOOKUPKEY_H
#define FABLE_LIBPK_SREGIONLOOKUPKEY_H
// SRegionLookupKey (new shared header): the 12-byte key of libpk's region lookup lists, the position and its cached length. Layout: landed
// constructor 0x00C46550 and operator< 0x00C466C0. libpk has no PDB: descriptive names, as the landed 0x00C466C0 spells them.
#include "engine/C2DVector.h"
struct SRegionLookupKey {
    C2DVector Position;                         // +0x00
    float     Length;                           // +0x08
};
bool __fastcall operator==(const C2DVector& a, const C2DVector& b);                  // 0x00C46DC0
bool __fastcall operator==(const SRegionLookupKey& a, const SRegionLookupKey& b);    // 0x00C466B0
bool __fastcall operator<(const SRegionLookupKey& a, const SRegionLookupKey& b);     // 0x00C466C0
#endif
