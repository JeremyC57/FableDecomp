#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEGUILDMASTERPOWERUPHEAL_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEGUILDMASTERPOWERUPHEAL_H
// New header (row 0x008DDD70 OnActivate): NCreatureMode::CModeGuildmasterPowerUpHeal : CModeStandBase, the third class beside
// CModeGuildmasterPowerUpShield / Speed (same base). Member functions: Ego_r.pdb + FableWin.pdb spellings. The data members are not
// declared (OnActivate reads none), so the class size is not modelled: do not allocate or derive from it here.
// Needs FABLE_RETAIL_CMODEBASE_VIRTUALS and FABLE_RETAIL_CMODESTANDBASE.
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeGuildmasterPowerUpHeal : public CModeStandBase {
public:
    CModeGuildmasterPowerUpHeal(CThing& thing);
    CModeGuildmasterPowerUpHeal(CThing& thing, float time);
    virtual unsigned long GetType() const;
    virtual void FrameUpdate();
    virtual void OnActivate();                                           // 0x008DDD70
    virtual void OnDeactivate();
};
}
#endif
