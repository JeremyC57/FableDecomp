// std::list::remove(const value_type& val) -- (list<CIntelligentPointer<CThing > >) STLport: erase every node whose pointer equals val (here the null pointer CTCVillage::ClearOutNullMembers passes)
// Leaf: ?remove@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065DE8A, 66 bytes (unaligned, frame pointer: a size-optimised TU), thiscall `ret 4`.
// Identity (proven): std::list<CIntelligentPointer<CThing > >::remove; evidence: CTCVillage::ClearOutNullMembers 0x0065890B calls it at 0x0065897D, 0x0065899A, 0x006589B7 on VillageTorches +0x30, VillageHorns +0x34, VillageGates +0x38 (Ego_r.pdb CTCVillage list<CIntelligentPointer<CThing> > members; the retail 4-byte lists run from +0x28 in PDB order, the 12-byte PlayersCrimes set before VillageMarkers +0x70) with a null CIntelligentPointer<CThing> temporary; its equality callee 0x0065D691 is that element's own operator== instantiation; other callers: 0x006A16A0, 0x006A1F80, 0x006AEBA0, 0x006D5180, 0x006D53C0, 0x006D56E0, 0x0071A8F0, 0x0071B1B0, 0x0074C130, 0x007FB500, 0x007FC9D0, 0x007FDEB0, 0x007FDEF0, 0x007FDF60.
// Label: the manifest's "SetScriptBrushThingsToMove" is propagated (family H092: six list<CIntelligentPointer<T> >::remove COMDATs, one per T).
// Callees: operator==(const CIntelligentPointer<CThing >&, const CIntelligentPointer<CThing >&) 0x0065D691 (__fastcall, PDB
//   ??$?8...@@YI_N...), list::erase(iterator) 0x004B7CA0 (hidden return pointer, `ret 8`).
// Shape: STLport 4.6 list<T>::remove -- `if (__val == *__first) erase(__first);` with the successor taken first; the list is the 4-byte
//   STLport head-node pointer; the iterator's user copy constructor builds erase's by-value argument in place (`push ecx` then a
//   store through esp).
class CThing;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL            // erase(iterator) 0x004B7CA0 is called out of line
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
template <class T> bool __fastcall operator==(const CIntelligentPointer<T>& a, const CIntelligentPointer<T>& b);
#pragma optimize("y", off)            // set after the headers: the instance is size code with a frame pointer, the headers' plain inline functions stay speed code as in retail
#pragma optimize("s", on)
template void std::list<CIntelligentPointer<CThing > >::remove(const CIntelligentPointer<CThing >& __val);