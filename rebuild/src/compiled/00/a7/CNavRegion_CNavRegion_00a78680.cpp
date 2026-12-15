// CNavRegion::CNavRegion(long map_index, long internal_index) -- build a navigation region: an empty connection list (one malloc'd sentinel
//   node), RegionID = (map_index & 0xFFFF) << 16, then |= internal_index & 0xFFFF (two assignments), MostRecentSearchID = 0.
// Leaf: ??0CNavRegion@@QAE@JJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A78680, 62 bytes (+ int3 padding to 64), thiscall `ret 8`; no direct caller (Ego_r.pdb ??0CNavRegion@@QAE@JJ@Z).
// Advisor kit r25 (2026-12-15; Codex 2026-12-15 Q1; EXTRA_RULES 2026-12-08 block on 0x00A7A0A0): the owner takes the header's in-class
//   body (engine/CNavRegion.h FABLE_RETAIL_NAV_REGION_PACK_ID_PASS32: the max_index local, two dead-arm bounds asserts and the two RegionID
//   assignments, from Ego_d lines 37..41 and FableWin 0327DD60..0327E076) in the nf86 / nf88 pick-any form, replacing a row-local model
//   with its own `^` text. One text then gives every retail site: this 62-byte body (VC7.1 folds the two assignments to the XOR at
//   0x00A786AA), LoadFromFile's expansion (XOR at 0x00A7B079) and SetUpRegions' three expansions (OR at 0x00A7A0CD / 0x00A7A1D6 /
//   0x00A7A35B). Measured (kit r25 logs/PROBES.txt): the COMDAT this object emits equals HEAD's strong definition in size, bytes and its
//   one relocation (malloc at +0x0D); only the selection changes (nodup -> any). HEAD's owner and HEAD's 0x00A7AF60 both defined it
//   strongly (LNK2005 in a link of the two); with the pick-any form every definer emits the same COMDAT and the link is clean.
#define FABLE_RETAIL_NAV_REGION_PACK_ID_PASS32
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "engine/CNavRegion.h"
namespace {
// Fidelity: scaffolding, not retail (nf86 / nf88): references the header's inline constructor so this object emits its pick-any COMDAT;
// the helper's name is per TU and it is never called.
void ReferenceNavRegionCtor(void* storage, long map_index, long internal_index)
{
    new (storage) CNavRegion(map_index, internal_index);
}
}
