#ifndef FABLE_ENGINE_MODE_KNOCKED_DOWN_H
#define FABLE_ENGINE_MODE_KNOCKED_DOWN_H
#ifdef FABLE_RETAIL_KNOCKDOWN_INITIALISE_PASS28
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
// FableWin 0281c1d0, Ego_r class layout and native 0x28 allocation.
class CModeKnockedDown : public CTCCreatureModeManager::CModeBase {
public:
    CModeKnockedDown(CThing& owner,const CCharString& name): CModeBase(owner), Filter(name) {}
    virtual unsigned long GetType() const;
#ifdef FABLE_RETAIL_CMODEKNOCKEDDOWN_GETANIMFILTER
    // Opt-in (account C, 2026-12-24, row 0x008664F0, which emits the class table 0x01267E78): slot 4, FableWin.pdb
    // ?GetAnimFilter@CModeKnockedDown@NCreatureMode@@UBEABVCAnimFilterBase@@XZ. Declaration only: an override adds no slot and no layout.
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x007408B0
#endif
    virtual void OnActivate();
    virtual void OnDeactivate();
private:
    CAnimFilterOfGroup Filter;
};
}
#endif
#endif
