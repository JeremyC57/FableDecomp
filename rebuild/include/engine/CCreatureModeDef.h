#ifndef FABLE_ENGINE_CCREATUREMODEDEF_RETAIL_H
#define FABLE_ENGINE_CCREATUREMODEDEF_RETAIL_H
// New header (wfh4 WH4B-DEFS, F-WB1-DEFS, 2026-12-01; text from wfb1 WFB1P1; row 0x004E0B7D (frees AvailableIdleModes +0x34)). Only the generated pad model engine/_quarantine/CCreatureModeDef.h
// existed (guard FABLE_ENGINE_CCREATUREMODEDEF_H, not reused; base flattened into pads). RTTI .?AVCCreatureModeDef@@ : CSubDefClassBase : CDefClassBase :
// CDefPointeeBase : CResource, vtable 0x01241704. Members: Ego_r.pdb names / order (struct_layouts_egor.tsv, sizeof 68) at the retail
// offsets (packed 0x25-byte def base, 12-byte STLport containers): sizeof 0x40. No destructor is declared: retail's is the implicit one
// (it stores no CCreatureModeDef vftable). Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CSubDefClassBase.h"
class CCreatureModeDef : public CSubDefClassBase {
public:
    long DefaultCreatureMode;                                           // +0x28
    long InitialCreatureMode;                                           // +0x2c
    long DefaultWeaponCreatureMode;                                     // +0x30
    std::vector<long> AvailableIdleModes;                               // +0x34
};
FABLE_STATIC_ASSERT(offsetof(CCreatureModeDef, DefaultCreatureMode) == 0x28);
FABLE_STATIC_ASSERT(offsetof(CCreatureModeDef, AvailableIdleModes) == 0x34);
FABLE_STATIC_ASSERT(sizeof(CCreatureModeDef) == 0x40);
#endif // FABLE_ENGINE_CCREATUREMODEDEF_RETAIL_H
