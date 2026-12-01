#ifndef FABLE_ENGINE_CCARRYINGDEF_RETAIL_H
#define FABLE_ENGINE_CCARRYINGDEF_RETAIL_H
// New header (wfh4 WH4B-DEFS, F-WB1-DEFS, 2026-12-01; text from wfb1 WFB1P1; row 0x004DFE94 (frees AvailableCarrySlots +0x28)). Only the generated pad model engine/_quarantine/CCarryingDef.h
// existed (guard FABLE_ENGINE_CCARRYINGDEF_H, not reused; base flattened into pads). RTTI .?AVCCarryingDef@@ : CSubDefClassBase : CDefClassBase :
// CDefPointeeBase : CResource, vtable 0x01241194. Members: Ego_r.pdb names / order (struct_layouts_egor.tsv, sizeof 60) at the retail
// offsets (packed 0x25-byte def base, 12-byte STLport containers): sizeof 0x38. No destructor is declared: retail's is the implicit one
// (it stores no CCarryingDef vftable). Needs FABLE_RETAIL_DEF_CLASS_BASE. Needs FABLE_RETAIL_CDEFSTRINGTABLE / FABLE_RETAIL_CCHARSTRING for CDefString.
#include <stddef.h>
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CSubDefClassBase.h"
class CCarryingDef : public CSubDefClassBase {
public:
    std::vector<long> AvailableCarrySlots;                              // +0x28
    CDefString OverriddenDummyObject;                                   // +0x34
};
FABLE_STATIC_ASSERT(offsetof(CCarryingDef, AvailableCarrySlots) == 0x28);
FABLE_STATIC_ASSERT(offsetof(CCarryingDef, OverriddenDummyObject) == 0x34);
FABLE_STATIC_ASSERT(sizeof(CCarryingDef) == 0x38);
#endif // FABLE_ENGINE_CCARRYINGDEF_RETAIL_H
