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
#ifdef FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CSkeletalMorphDef"); }
#endif
#ifdef FABLE_RETAIL_CSKELETALMORPHDEF_VIRTUAL_DECLS
    // Opt-in (wfh5 F-WH4-DEFS-5; unit 0x004E2895 the implicit constructor + 0x004E3DEF the scalar deleting destructor): declarations only, no
    // layout change. The overrides retail's vftable 0x012429EC holds in slots 18 / 19 / 20 (rebuild/manifest/rtti-vtables-full.tsv:
    // Transfer 0x004E7E36, Copy 0x004E28B6, GetSizeofClass 0x004E28B2), in the
    // spellings of the pure virtuals of engine/CDefClassBase.h: each overrides a base virtual, no new slot. Without them the class is
    // abstract and VC7.1 cannot emit its vftable or its deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CSKELETALMORPHDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x004E3DD9 CSkeletalMorphDef::Alloc): the static allocator ?Alloc@CSkeletalMorphDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(17, offsetof(CSkeletalMorphDef, SkeletalMorphs) == 0x28);
FABLE_STATIC_ASSERT_AT(18, sizeof(CSkeletalMorphDef) == 0x34);
#endif // FABLE_ENGINE_CSKELETALMORPHDEF_RETAIL_H
