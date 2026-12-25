#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEDRAGONGETHIT_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEDRAGONGETHIT_H
// NCreatureMode::CModeDragonGetHit (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x012683E4; names Ego_r.pdb + FableWin.pdb.
// Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
// Layout: Ego_r.pdb members, sizeof 0x80 in retail. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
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
#include "engine/CIntelligentPointer.h"
namespace NCreatureMode {
class CModeDragonGetHit : public CModeStandBase {
public:
    CModeDragonGetHit(CThing& thing);                                    // 0x007419B0
    virtual unsigned long GetType() const;                               // slot 1, 0x00741A40
    virtual void FrameUpdate();                                          // slot 3, 0x008E06E0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00741A50
    virtual void OnActivate();                                           // slot 5, 0x008D7510
    virtual void OnDeactivate();                                         // slot 6, 0x008D69D0
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    CIntelligentPointer<CThing> PTarget;                                 // +0x74
    long Timer;                                                          // +0x7c
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeDragonGetHit) == 0x80);
#endif
