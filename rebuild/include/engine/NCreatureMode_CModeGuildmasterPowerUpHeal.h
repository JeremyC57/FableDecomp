#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEGUILDMASTERPOWERUPHEAL_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEGUILDMASTERPOWERUPHEAL_H
// New header (row 0x008DDD70 OnActivate): NCreatureMode::CModeGuildmasterPowerUpHeal : CModeStandBase, the third class beside
// CModeGuildmasterPowerUpShield / Speed (same base). Member functions: Ego_r.pdb + FableWin.pdb spellings. The data members are not
// declared (OnActivate reads none), so the class size is not modelled: do not allocate or derive from it here.
// Needs FABLE_RETAIL_CMODEBASE_VIRTUALS and FABLE_RETAIL_CMODESTANDBASE.
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#ifdef FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingAICreature;
#endif
namespace NCreatureMode {
class CModeGuildmasterPowerUpHeal : public CModeStandBase {
public:
    CModeGuildmasterPowerUpHeal(CThing& thing);
    CModeGuildmasterPowerUpHeal(CThing& thing, float time);
    virtual unsigned long GetType() const;
    virtual void FrameUpdate();
    virtual void OnActivate();                                           // 0x008DDD70
    virtual void OnDeactivate();
#ifdef FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS
    // Opt-in (account C, 2026-12-24, row 0x00742CE0, which emits the class table 0x012685BC): slot 4 and the members (Ego_r.pdb; the same four as CModeGuildmasterPowerUpShield). With it the class has retail's size.
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00742D90
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    long Timer;                                                          // +0x74
    std::vector<CIntelligentPointer<CThing> > LightningBeamParticleEmitters;   // +0x78
    std::vector<CIntelligentPointer<CThingAICreature> > Guards;          // +0x84
#endif
};
}
#ifdef FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeGuildmasterPowerUpHeal) == 0x90);
#endif
#endif
