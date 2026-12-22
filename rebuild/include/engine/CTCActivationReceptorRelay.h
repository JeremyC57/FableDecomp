#ifndef FABLE_ENGINE_CTCACTIVATIONRECEPTORRELAY_H
#define FABLE_ENGINE_CTCACTIVATIONRECEPTORRELAY_H
// CTCActivationReceptorRelay (rows 0x004DE6B3, 0x007F81E0): RTTI base CTCActivationReceptorBase, vftable 0x012414EC. Method names, access and
// signatures: Ego_r.pdb and FableWin.pdb. Only what the rows need is declared; members are not modelled (no size assertion).
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#define FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#endif
#ifndef FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_VSLOTS
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_VSLOTS
#endif
#include "engine/CTCActivationReceptorBase.h"
class CTCActivationReceptorRelay : public CTCActivationReceptorBase {
public:
    virtual void Activate();                                             // 28 0x007F81C0
    virtual void Deactivate();                                           // 29 0x007F81E0
    virtual bool SetSelfTriggeringIfTriggerPresent();                    // 30 0x004DE6B3
private:
    void SetTriggerState(bool state);                                    // 0x007F8160
};
#endif
