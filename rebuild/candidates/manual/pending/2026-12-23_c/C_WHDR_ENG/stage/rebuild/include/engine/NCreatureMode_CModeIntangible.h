#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEINTANGIBLE_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEINTANGIBLE_H
// NCreatureMode::CModeIntangible : CModeDragonBase (retail RTTI). Members: Ego_r.pdb type record; retail size 0x44 (operator new in 0x008CCD70).
// Needs FABLE_RETAIL_CMODEDRAGONBASE_MODEBASE, FABLE_RETAIL_CMODEBASE_VIRTUALS and FABLE_RETAIL_CINTELLIGENTPOINTER. Declarations only.
#include "engine/CModeDragonBase.h"
#include "engine/CCountedPointer.h"
class CCreatureActionBase;
namespace NCreatureMode {
class CModeIntangible : public CModeDragonBase {
#ifdef FABLE_RETAIL_CMODEINTANGIBLE_VIRTUAL_DTOR // opt-in: Fable.exe calls the destructor out of line in the deleting destructor 0x00741EB0
public: virtual ~CModeIntangible();
private:
#endif
public:
    CModeIntangible(CThing& thing, float seconds, CCreatureActionBase* action_on_deactivate);   // 0x008E72D0
    virtual unsigned long GetType() const;
    virtual void FrameUpdate();                              // 0x008E7600
    virtual void OnActivate();
    virtual void OnDeactivate();                             // 0x008E74F0
private:
    long Timer;                                              // +0x30
    long BossPhase;                                          // +0x34
    bool WasDamageable;                                      // +0x38
    CCountedPointer<CCreatureActionBase> PActionOnDeactivate; // +0x3c
};
FABLE_STATIC_ASSERT_AT(22, sizeof(CModeIntangible) == 0x44);
}
#endif
