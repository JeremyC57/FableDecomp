#ifndef FABLE_ENGINE_NCREATUREMODE_CMODECHARGEFORCEPUSH_H
#define FABLE_ENGINE_NCREATUREMODE_CMODECHARGEFORCEPUSH_H
// NCreatureMode::CModeChargeForcePush (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x01268328; names Ego_r.pdb + FableWin.pdb.
// Layout: Ego_r.pdb (no STL container, so the offsets are retail's), sizeof 0x78. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
// FABLE_RETAIL_CMODESTANDBASE_* switches below; without them the table would be shorter than retail's 12 slots.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class CModeChargeForcePush : public CModeStandBase {
public:
    CModeChargeForcePush(CThing& thing);                                 // 0x00741730
    CModeChargeForcePush(CThing& thing, bool only_hit_enemies);          // 0x008BD7F0
    virtual unsigned long GetType() const;                               // slot 1, 0x007417B0
    virtual void FrameUpdate();                                          // slot 3, 0x008DFF50
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x007417C0
    virtual void OnActivate();                                           // slot 5, 0x008D6960
    virtual void OnDeactivate();                                         // slot 6, 0x008D6980
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    bool OnlyHitEnemies;                                                 // +0x74
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeChargeForcePush) == 0x78);
#endif
