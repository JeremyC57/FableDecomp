#ifndef FABLE_ENGINE_CANIMFILTEROF2GROUPS_H
#define FABLE_ENGINE_CANIMFILTEROF2GROUPS_H
// New header (wfb1 WFB1P3, 2026-12-01, row 0x00739DD0 the implicit ~CAnimFilterOf2Groups). No engine header modelled the class (the
// landed rows 0x0073E040 / 0x0073E9D0 / 0x0073EA00 / 0x0073EA40 / 0x0073EA70 carry row-local models). RTTI .?AVCAnimFilterOf2Groups@@ :
// CAnimFilterBase, vtable 0x01267578 (slot 0 operator() 0x0073EA00, slot 1 Clone 0x0073EA70, slot 2 the scalar deleting destructor
// 0x0073EA40). Members: Ego_r.pdb names / order / offsets (struct_layouts_egor.tsv, sizeof 20). Methods: Ego_r.pdb + FableWin.pdb
// ??RCAnimFilterOf2Groups@@UBE_NABVCAnimationEntry@@@Z, ?Clone@CAnimFilterOf2Groups@@UBEPAVCAnimFilterBase@@XZ; FableWin.pdb
// ??0CAnimFilterOf2Groups@@QAE@ABVCCharString@@0@Z, ?SetCurrentGroupNames@CAnimFilterOf2Groups@@QAEXABVCCharString@@0@Z,
// ??1CAnimFilterOf2Groups@@UAE@XZ. No destructor is declared: retail's is the implicit one (0x00739DD0 and the inline copy in
// 0x0073EA40 store no CAnimFilterOf2Groups vftable, only CAnimFilterBase's). Needs FABLE_RETAIL_CCHARSTRING for CCharString.
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CAnimFilterBase.h"
class CAnimFilterOf2Groups : public CAnimFilterBase {
public:
#ifdef FABLE_RETAIL_CANIMFILTEROF2GROUPS_INLINE_CTOR
    // Opt-in (account C, 2026-12-24, rows 0x0073FEA0, 0x009380E0, 0x009381B0): the constructor 0x0073E9D0 with its body; retail expands it in those rows (the call of 0x0073E040 stands in them).
    CAnimFilterOf2Groups(const CCharString& group1, const CCharString& group2) { SetCurrentGroupNames(group1, group2); }
#else
    CAnimFilterOf2Groups(const CCharString& group1, const CCharString& group2);          // 0x0073E9D0
#endif
    virtual bool operator()(const CAnimationEntry& entry) const;                         // slot 0  0x0073EA00
    virtual CAnimFilterBase* Clone() const;                                              // slot 1  0x0073EA70
    void SetCurrentGroupNames(const CCharString& group1, const CCharString& group2);     // 0x0073E040
    CCharString   Group1;                                                                // +0x04
    CCharString   Group2;                                                                // +0x08
    unsigned long Group1CRC;                                                             // +0x0c
    unsigned long Group2CRC;                                                             // +0x10
};
FABLE_STATIC_ASSERT(offsetof(CAnimFilterOf2Groups, Group1) == 0x4);
FABLE_STATIC_ASSERT(offsetof(CAnimFilterOf2Groups, Group2) == 0x8);
FABLE_STATIC_ASSERT(sizeof(CAnimFilterOf2Groups) == 0x14);
#endif // FABLE_ENGINE_CANIMFILTEROF2GROUPS_H
