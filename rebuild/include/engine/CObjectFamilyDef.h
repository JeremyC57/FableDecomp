#ifndef FABLE_RETAIL_PASS27_COBJECTFAMILYDEF_H
#define FABLE_RETAIL_PASS27_COBJECTFAMILYDEF_H
#ifdef FABLE_RETAIL_REWARD_PICKUP_PASS27
#include "engine/CParentDefClassBase.h"
class CObjectFamilyEntry {
public:
    long Object;
    long Probability;
};
class CObjectFamilyDef : public CParentDefClassBase {
public:
    long GetRandomObject() const;
#ifdef FABLE_RETAIL_COBJECTFAMILYDEF_HP28_DECLS
    // HP28 opt-in (2026-11-30, NF520 SLOT_QUEUE header_lane, row 0x0046C294): Ego_r.pdb / FableWin.pdb
    // ?Transfer@CObjectFamilyDef@@UAEXAAVCPersistContext@@@Z, the def's override of CDefClassBase::Transfer (virtual slot 18; retail
    // ??_7CObjectFamilyDef@@6B@ 0x01234A84 slot 18 = 0x0046C294, rtti-vtables-full.tsv). Declaration only; no layout change.
    virtual void Transfer(CPersistContext& context);                    // 0x0046C294 (slot 18)
#endif
#ifdef FABLE_RETAIL_COBJECTFAMILYDEF_HP29_DECLS
    // HP29 opt-in (2026-11-30, SLOT_PDB_CLASSES header_lane, row 0x0045853A; T3 nf324): FableWin.pdb ?GetSizeofClass@CObjectFamilyDef@@UAEKXZ
    // (one PDB), the def's override of CDefClassBase::GetSizeofClass (virtual slot 20; retail ??_7CObjectFamilyDef@@6B@ 0x01234A84 slot 20 =
    // 0x0045853A, rtti-vtables-full.tsv). Declaration only; no layout change.
    virtual unsigned long GetSizeofClass();                             // 0x0045853A (slot 20)
#endif
private:
    std::vector<CObjectFamilyEntry> Objects;
#ifdef FABLE_RETAIL_COBJECTFAMILYDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x00461329 CObjectFamilyDef::Alloc): the static allocator ?Alloc@CObjectFamilyDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_COBJECTFAMILYDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x00461329 CObjectFamilyDef::Alloc): declarations only, no layout change.
    // ??0CObjectFamilyDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x0045851D; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CObjectFamilyDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Copy@CObjectFamilyDef@@UAEXPBVCDefClassBase@@@Z 0x004611D6 (Ego_r.pdb + FableWin.pdb)
public:
    CObjectFamilyDef();
    virtual void Copy(const CDefClassBase*);
#endif
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CObjectFamilyDef)==0x48);
#endif
#endif
