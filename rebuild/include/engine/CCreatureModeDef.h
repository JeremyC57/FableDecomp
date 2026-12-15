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
#ifdef FABLE_RETAIL_CCREATUREMODEDEF_VIRTUAL_DECLS
    // Opt-in (wfh5 F-WH4-DEFS-5; unit 0x004DE7DC the implicit constructor + 0x004E0B61 the scalar deleting destructor): declarations only, no
    // layout change. The overrides retail's vftable 0x01241704 holds in slots 18 / 19 / 20 (rebuild/manifest/rtti-vtables-full.tsv:
    // Transfer 0x004E7EA7, Copy 0x004E2963, GetSizeofClass 0x004DE7F9), in the
    // spellings of the pure virtuals of engine/CDefClassBase.h: each overrides a base virtual, no new slot. Without them the class is
    // abstract and VC7.1 cannot emit its vftable or its deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CCREATUREMODEDEF_TYPENAME_INLINE
// Opt-in (PLAN3 N2 S2_SPLIT26D): FableWin.pdb ?StatGetTypeName@CCreatureModeDef@@SI?AVCCharString@@XZ (public static fastcall; its 47-byte body is
// emitted in the user object debug\tc_creature_mode_manager.obj, no Ego_r.pdb or Fable.exe copy: inline). Declaration here, the inline body at the end.
public: static CCharString FABLE_FASTCALL StatGetTypeName();
#endif
#ifdef FABLE_RETAIL_CCREATUREMODEDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x004E0B4B CCreatureModeDef::Alloc): the static allocator ?Alloc@CCreatureModeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(19, offsetof(CCreatureModeDef, DefaultCreatureMode) == 0x28);
FABLE_STATIC_ASSERT_AT(20, offsetof(CCreatureModeDef, AvailableIdleModes) == 0x34);
FABLE_STATIC_ASSERT_AT(21, sizeof(CCreatureModeDef) == 0x40);
#ifdef FABLE_RETAIL_CCREATUREMODEDEF_TYPENAME_INLINE
// The inline body (S2_SIZE2's out-of-class form), so a TU that instantiates GetSubDef<CCreatureModeDef> builds the "CCreatureModeDef" literal in place
// as the home 0x0073DBE0 does. Needs fable_string.h (CCharString complete). Declarations above unchanged.
inline CCharString FABLE_FASTCALL CCreatureModeDef::StatGetTypeName(){return CCharString("CCreatureModeDef",-1);}
#endif
#endif // FABLE_ENGINE_CCREATUREMODEDEF_RETAIL_H
