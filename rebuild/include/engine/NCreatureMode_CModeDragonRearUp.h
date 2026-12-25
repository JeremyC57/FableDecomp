#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEDRAGONREARUP_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEDRAGONREARUP_H
// NCreatureMode::CModeDragonRearUp (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x01268420; names Ego_r.pdb + FableWin.pdb.
// Layout: Ego_r.pdb members, sizeof 0x78 in retail. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
// FABLE_RETAIL_CMODESTANDBASE_* switches below; without them the table would be shorter than retail's.
#ifndef FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#endif
#ifndef FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE
#endif
#ifndef FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#endif
#ifndef FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#endif
#ifndef FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#endif
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class CModeDragonRearUp : public CModeStandBase {
public:
    CModeDragonRearUp(CThing& thing);                                    // 0x00741A90
    CModeDragonRearUp(CThing& thing, float seconds);                     // 0x008D84F0
    virtual unsigned long GetType() const;                               // slot 1, 0x00741B10
    virtual void FrameUpdate();                                          // slot 3, 0x008E0730
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00741B20
    virtual void OnActivate();                                           // slot 5, 0x008D69F0
    virtual void OnDeactivate();                                         // slot 6, 0x008D6A10
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    long Timer;                                                          // +0x74
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeDragonRearUp) == 0x78);
#endif
