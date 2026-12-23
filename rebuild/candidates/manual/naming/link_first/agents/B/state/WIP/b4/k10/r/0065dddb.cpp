// std::list::remove(const value_type& val) -- (list<CIntelligentPointer<CThingBuilding > >) STLport: erase every node whose pointer equals val (here the null pointer CTCVillage::ClearOutNullMembers passes)
// Leaf: ?remove@?$list@V?$CIntelligentPointer@VCThingBuilding@@@@V?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingBuilding@@@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065DDDB, 66 bytes (unaligned, frame pointer: a size-optimised TU), thiscall `ret 4`.
// Identity (proven): std::list<CIntelligentPointer<CThingBuilding > >::remove; evidence: CTCVillage::ClearOutNullMembers 0x0065890B calls it at 0x00658926 on VillageBuildings +0x28 (Ego_r.pdb CTCVillage list<CIntelligentPointer<CThingBuilding> > member; the retail 4-byte lists run from +0x28 in PDB order, the 12-byte PlayersCrimes set before VillageMarkers +0x70) with a null CIntelligentPointer<CThingBuilding> temporary; its equality callee 0x0065D655 is that element's own operator== instantiation.
// Label: the manifest's "SetScriptBrushThingsToMove" is propagated (family H092: six list<CIntelligentPointer<T> >::remove COMDATs, one per T).
// Callees: operator==(const CIntelligentPointer<CThingBuilding >&, const CIntelligentPointer<CThingBuilding >&) 0x0065D655 (__fastcall, PDB
//   ??$?8...@@YI_N...), list::erase(iterator) 0x0065DDB0 (hidden return pointer, `ret 8`).
// Shape: STLport 4.6 list<T>::remove -- `if (__val == *__first) erase(__first);` with the successor taken first; the list is the 4-byte
//   STLport head-node pointer; the iterator's user copy constructor builds erase's by-value argument in place (`push ecx` then a
//   store through esp).
class CThingBuilding;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL            // erase(iterator) 0x0065DDB0 is called out of line
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
template <class T> bool __fastcall operator==(const CIntelligentPointer<T>& a, const CIntelligentPointer<T>& b);
#pragma optimize("y", off)            // set after the headers: the instance is size code with a frame pointer, the headers' plain inline functions stay speed code as in retail
#pragma optimize("s", on)
template void std::list<CIntelligentPointer<CThingBuilding > >::remove(const CIntelligentPointer<CThingBuilding >& __val);