#ifndef FABLE_ENGINE_CANIMFILTEROF3GROUPS_H
#define FABLE_ENGINE_CANIMFILTEROF3GROUPS_H
// CAnimFilterOf3Groups (account C, 2026-12-24): the sibling of engine/CAnimFilterOf2Groups.h. RTTI .?AVCAnimFilterOf3Groups@@ : CAnimFilterBase, class table 0x01267480.
// Members Ego_r.pdb (sizeof 28); the constructor ??0CAnimFilterOf3Groups@@QAE@ABVCCharString@@00@Z. No destructor is declared: retail's 0x00739DF0 is the
// compiler-generated one (it stores no table of this class). Needs FABLE_RETAIL_CCHARSTRING.
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CAnimFilterBase.h"
class CAnimFilterOf3Groups : public CAnimFilterBase {
public:
    CAnimFilterOf3Groups(const CCharString& group1, const CCharString& group2, const CCharString& group3);   // 0x0073E0D0
    virtual bool operator()(const CAnimationEntry& entry) const;         // slot 0
    virtual CAnimFilterBase* Clone() const;                              // slot 1
private:
    CCharString   Group1;                                                // +0x04
    CCharString   Group2;                                                // +0x08
    CCharString   Group3;                                                // +0x0c
    unsigned long Group1CRC;                                             // +0x10
    unsigned long Group2CRC;                                             // +0x14
    unsigned long Group3CRC;                                             // +0x18
};
FABLE_STATIC_ASSERT(sizeof(CAnimFilterOf3Groups) == 0x1c);
#endif
