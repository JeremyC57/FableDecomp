// std::for_each(std::list<CIntelligentPointer<CThingBuilding> >::iterator first, std::list<CIntelligentPointer<CThingBuilding> >::iterator last, CNearestBuildingWithProperty f) -- feeds every building of a list to the nearest-building functor and returns a copy of it
// Leaf: ??$for_each@U?$_List_iterator@V?$CIntelligentPointer@VCThingBuilding@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@VCNearestBuildingWithProperty@@@std@@YI?AVCNearestBuildingWithProperty@@U?$_List_iterator@V?$CIntelligentPointer@VCThingBuilding@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@0@0V1@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F5D2, 50 bytes, `ret 20h`. Caller: 0x00658E66 (AI find-nearest-building). Callees:
// CNearestBuildingWithProperty::operator()(CIntelligentPointer<CThingBuilding>*) @ 0x0065F056 and its copy ctor @ 0x0065D750 (manifest).
// STLport 4.6 `for_each` (stlport/fable_algorithm.h) over std::list; the iterator is `_List_iterator`, one node pointer with a user copy ctor, so `__fastcall` passes it on the stack and only the hidden functor pointer is in ecx.
// Size TU (`#pragma optimize("s", on)`, ebp frame chosen by VC, `jmp` to the loop test); the result is copy-constructed
// out of line from the argument slot.
class CThing;
class CThingBuilding;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "stlport/fable_containers.h"
#pragma optimize("s", on)                      // after the containers header: the copy of _M_incr 0x0041C7A0 is not a size function
#include "stlport/fable_algorithm.h"
class CNearestBuildingWithProperty {             // 0x18 bytes
public:
    long m_words[6];
    CNearestBuildingWithProperty(const CNearestBuildingWithProperty& other);   // 0x0065D750 (out of line)
    void operator()(const CIntelligentPointer<CThingBuilding>& building);       // 0x0065F056 (out of line)
};
typedef std::list<CIntelligentPointer<CThingBuilding> >::iterator CIterator;
template CNearestBuildingWithProperty __fastcall std::for_each(CIterator, CIterator, CNearestBuildingWithProperty);
