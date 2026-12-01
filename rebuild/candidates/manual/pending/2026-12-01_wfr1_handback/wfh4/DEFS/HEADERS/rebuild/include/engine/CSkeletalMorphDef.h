#ifndef FABLE_ENGINE_CSKELETALMORPHDEF_RETAIL_H
#define FABLE_ENGINE_CSKELETALMORPHDEF_RETAIL_H
// New header (wfh4 WH4B-DEFS, F-WB1-DEFS, 2026-12-01; text from wfb1 WFB1P1; row 0x004E3E0B (frees SkeletalMorphs +0x28)). Only the generated pad model engine/_quarantine/CSkeletalMorphDef.h
// existed (guard FABLE_ENGINE_CSKELETALMORPHDEF_H, not reused; base flattened into pads). RTTI .?AVCSkeletalMorphDef@@ : CSubDefClassBase : CDefClassBase :
// CDefPointeeBase : CResource, vtable 0x012429EC. Members: Ego_r.pdb names / order (struct_layouts_egor.tsv, sizeof 56) at the retail
// offsets (packed 0x25-byte def base, 12-byte STLport containers): sizeof 0x34. No destructor is declared: retail's is the implicit one
// (it stores no CSkeletalMorphDef vftable). Needs FABLE_RETAIL_DEF_CLASS_BASE. Needs FABLE_RETAIL_CDEFSTRINGTABLE / FABLE_RETAIL_CCHARSTRING for CDefString.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CArray.h"
#include "engine/CDefString.h"
#include "engine/CSubDefClassBase.h"
class CSkeletalMorphDef : public CSubDefClassBase {
public:
    CArray<CDefString> SkeletalMorphs;                                  // +0x28
};
FABLE_STATIC_ASSERT(offsetof(CSkeletalMorphDef, SkeletalMorphs) == 0x28);
FABLE_STATIC_ASSERT(sizeof(CSkeletalMorphDef) == 0x34);
#endif // FABLE_ENGINE_CSKELETALMORPHDEF_RETAIL_H
