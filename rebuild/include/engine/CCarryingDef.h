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
#ifdef FABLE_RETAIL_CCARRYINGDEF_STATGETTYPENAME
    // Add-only opt-in (row 0x006A2540 CTCCarrying::OnCreate): the inline class-name accessor CDefClassBase::GetSubDef<CCarryingDef> 0x006A2FA0 builds its
    // lookup key from (Ego_r.pdb / FableWin.pdb ?StatGetTypeName@CCarryingDef@@SI?AVCCharString@@XZ, literal "CCarryingDef"). No layout change.
    static CCharString __fastcall StatGetTypeName() { return CCharString("CCarryingDef", -1); }
#endif
    std::vector<long> AvailableCarrySlots;                              // +0x28
    CDefString OverriddenDummyObject;                                   // +0x34
#ifdef FABLE_RETAIL_CCARRYINGDEF_VIRTUAL_DECLS
    // Opt-in (wfh5 F-WH4-DEFS-5; unit 0x004DD8FF the implicit constructor + 0x004DFE78 the scalar deleting destructor): declarations only, no
    // layout change. The overrides retail's vftable 0x01241194 holds in slots 18 / 19 / 20 (rebuild/manifest/rtti-vtables-full.tsv:
    // Transfer 0x004E77C8, Copy 0x004E1DDC, GetSizeofClass 0x004DD920), in the
    // spellings of the pure virtuals of engine/CDefClassBase.h: each overrides a base virtual, no new slot. Without them the class is
    // abstract and VC7.1 cannot emit its vftable or its deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CCARRYINGDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x004DFE62 CCarryingDef::Alloc): the static allocator ?Alloc@CCarryingDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(18, offsetof(CCarryingDef, AvailableCarrySlots) == 0x28);
FABLE_STATIC_ASSERT_AT(19, offsetof(CCarryingDef, OverriddenDummyObject) == 0x34);
FABLE_STATIC_ASSERT_AT(20, sizeof(CCarryingDef) == 0x38);
#endif // FABLE_ENGINE_CCARRYINGDEF_RETAIL_H
