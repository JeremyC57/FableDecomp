#ifndef FABLE_ENGINE_NCREATUREMODE_CMODESLEEPBED_H
#define FABLE_ENGINE_NCREATUREMODE_CMODESLEEPBED_H
// NCreatureMode::CModeSleepBed (account C, 2026-12-24): the whole class for the rows that emit its table 0x01275760. Base CTCCreatureModeManager::CModeBase (RTTI), members
// Ego_r.pdb, sizeof 0x34; names Ego_r.pdb + FableWin.pdb. The constructor is inline: 0x00848DB0 expands it, 0x0084B7C0 is its own copy. Needs FABLE_RETAIL_CMODEBASE_CTOR,
// FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CCOUNTEDPOINTER and FABLE_RETAIL_CANIMFILTEROFGROUP_CTOR with _IMPLICIT_DTOR; the table has 12 slots under FABLE_RETAIL_CMODEBASE_VIRTUALS.
#ifndef FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#endif
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CCountedPointer.h"
class CCreatureActionBase;
namespace NCreatureMode {
class CModeSleepBed : public CTCCreatureModeManager::CModeBase {
public:
    CModeSleepBed(CThing& thing, const CCharString& sleepAnimName, const CCharString& group)   // 0x0084B7C0
        : CTCCreatureModeManager::CModeBase(thing), Filter(group), SleepAnimName(sleepAnimName)
    {
    }
    // slot 0 through the implicit destructor 0x0084B840 (it stores no table of this class)
    virtual unsigned long GetType() const;                               // slot 1, 0x0084B800
    virtual void AnimUpdate(CAnimateThing& animation);                   // slot 2, 0x008D6CB0
    virtual void FrameUpdate();                                          // slot 3, 0x008D6D40
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x0084B810
private:
    CAnimFilterOfGroup Filter;                                           // +0x1c
    CCharString SleepAnimName;                                           // +0x28
    CCountedPointer<CCreatureActionBase> PRemoveAction;                  // +0x2c
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeSleepBed) == 0x34);
#endif
