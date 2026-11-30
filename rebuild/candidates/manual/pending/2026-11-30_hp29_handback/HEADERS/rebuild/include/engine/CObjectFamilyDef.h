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
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CObjectFamilyDef)==0x48);
#endif
#endif
