// CNavRegion::CNavRegion(const CNavRegion& other) -- copy a navigation region: its id, a deep copy of its connection list (fresh sentinel, every counted connection pointer copied) and its most-recent search id
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A83110, 81 bytes (+ int3 padding), thiscall `ret 4`, returns this.
// Identity: callers 0x00A7A0F8 / 0x00A7A200 (CNavQuadTree 0x00A7A0A0), 0x00A7B09F (CNavQuadTree::LoadFromFile), 0x00A839F5,
//   0x00A840F9, 0x00A84619, 0x00A84BBC -- the CNavQuadTree TU's list<CNavRegion> (Regions) node construction and region
//   copies. Ego_r.pdb CNavRegion = {long RegionID +0; list<CCountedPointer<CNavRegionConnection> > Connections +4; long
//   MostRecentSearchID +0x10}; with retail's 4-byte STLport list the record is 12 bytes and MostRecentSearchID sits at +8
//   (the PDB layout disagrees with the bytes, so the class is modelled locally). The catalog label "List_Construct" is
//   descriptive.
// Callees: malloc 0x00BFEA0E (the list sentinel, 0x10-byte nodes = links + an 8-byte CCountedPointer),
//   list<CCountedPointer<CNavRegionConnection> >::_M_insert_dispatch(pos, first, last, const __false_type&) @ 0x00A80E90.
// Shape: the memberwise copy constructor (as VC generates it): RegionID, STLport's inline list copy constructor (proxy
//   zeroed, sentinel malloc'd and self-linked, `insert(begin(), x.begin(), x.end())` with the position iterator built in
//   its argument slot and the empty tag homed in the dead `other` slot -- same-TU _M_insert_dispatch stand-in), then
//   MostRecentSearchID.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a83110 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??0CNavRegion@@QAE@ABV0@@Z
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavRegion.h"
// CNavQuadTree::SetUpRegions appends a temporary with this original list operation.
template void std::list<CNavRegion>::push_back(const CNavRegion&);
