#ifndef FABLE_ENGINE_CCARRYSLOTDEF_H
#define FABLE_ENGINE_CCARRYSLOTDEF_H
// New shared header (agentC32, row 0x006A1A00 CTCCarrying::GetCarriedThingInterpolatedPosAndOrientation; the generated one sits in
// engine/_quarantine/): Ego_r.pdb CCarrySlotDef, 0x38 bytes (struct_layouts_egor.tsv: DummyPosName CDefString +0x28, DummyPosIndex
// long +0x2C, PrimarySlot bool +0x30, SecondaryDummyPosName CDefString +0x34; RECONCILE.tsv agrees from the landed Transfer
// 0x00452256), a global-index def (CDefinitionManager::GetDef<CCarrySlotDef> 0x006A3060). Retail reads +0x28 (GetString) and +0x34
// (operator!= / GetString) at 0x006A1A85 / 0x006A1BD3 / 0x006A1C57. Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include "engine/CDefClassBase.h"
#include "engine/CDefString.h"
class CPersistContext;
#ifdef FABLE_RETAIL_CCARRYSLOTDEF_SUBDEF_BASE
// Opt-in (row 0x0044C1DC): the base is CSubDefClassBase, as the class records of both PDBs and the call of its constructor 0x0044C0C0 show. No layout change.
#include "engine/CSubDefClassBase.h"
class CCarrySlotDef : public CSubDefClassBase {
#else
class CCarrySlotDef : public CDefClassBase {
#endif
public:
    virtual void Transfer(CPersistContext&);               // Ego_r ?Transfer@CCarrySlotDef@@UAEXAAVCPersistContext@@@Z
    virtual void Copy(const CDefClassBase*);                // Ego_r ?Copy@CCarrySlotDef@@UAEXPBVCDefClassBase@@@Z
    CDefString DummyPosName;                                 // +0x28
    long       DummyPosIndex;                                // +0x2C
    bool       PrimarySlot;                                  // +0x30
    CDefString SecondaryDummyPosName;                        // +0x34
#ifdef FABLE_RETAIL_CCARRYSLOTDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CCarrySlotDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CCARRYSLOTDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x0044C1F6: ?GetSizeofClass@CCarrySlotDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CCARRYSLOTDEF_CTOR_DECL
    // Opt-in (agent DEF, 2026-12-06, row 0x0044F73D CCarrySlotDef::Alloc): declaration only, no layout change. ??0CCarrySlotDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the
    // landed out-of-line default constructor 0x0044C1DC; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
public:
    CCarrySlotDef();
#endif
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CCarrySlotDef) == 0x38);
#endif
