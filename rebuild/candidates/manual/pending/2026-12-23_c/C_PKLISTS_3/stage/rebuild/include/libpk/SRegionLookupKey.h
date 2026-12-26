#ifndef FABLE_LIBPK_SREGIONLOOKUPKEY_H
#define FABLE_LIBPK_SREGIONLOOKUPKEY_H
// SRegionLookupKey (new shared header): the 12-byte key of libpk's region lookup lists, the position and its cached length. Layout: landed
// constructor 0x00C46550 and operator< 0x00C466C0. libpk has no PDB: descriptive names, as the landed 0x00C466C0 spells them.
#include "engine/C2DVector.h"
#include "rebuild_abi.h"
struct SRegionLookupKey {
    C2DVector Position;                         // +0x00
    float     Length;                           // +0x08
#ifdef FABLE_RETAIL_SREGIONLOOKUPKEY_POSITION_CTOR   // opt-in (kit C_PKLISTS_3, row 0x00C465F0): the key of a position; the copy out of line is 0x00C46550
    SRegionLookupKey(const C2DVector& position) : Position(position), Length(position.GetLength()) { }
#endif
};
bool __fastcall operator==(const C2DVector& a, const C2DVector& b);                  // 0x00C46DC0
bool __fastcall operator==(const SRegionLookupKey& a, const SRegionLookupKey& b);    // 0x00C466B0
bool __fastcall operator<(const SRegionLookupKey& a, const SRegionLookupKey& b);     // 0x00C466C0

// The item of the region map's list, 16 bytes. Descriptive names, as in the landed 0x00C465B0, 0x00C465E0 and 0x00C46860. 0x00C465F0 (MarkRegion) shows the
// layout: `new` of 10h bytes (0x00C4663C), the word at +0x00 set to 0 there (0x00C46658) and to 1 when the region is visited (0x00C46690), then the key.
struct SRegionNode {
    const SRegionLookupKey& GetKey() const { return m_key; }
    long m_visited;                             // +0x00
    SRegionLookupKey m_key;                     // +0x04
#ifdef FABLE_RETAIL_SREGIONLOOKUPKEY_POSITION_CTOR
    SRegionNode(const C2DVector& position) : m_visited(0), m_key(position) { }
#endif
};
FABLE_STATIC_ASSERT_AT(22, sizeof(SRegionNode) == 0x10);
#endif
