#ifndef FABLE_ENGINE_CTCACTIVATIONRECEPTORCREATUREGENERATOR_H
#define FABLE_ENGINE_CTCACTIVATIONRECEPTORCREATUREGENERATOR_H
// CTCActivationReceptorCreatureGenerator (rows 0x004DE65D, 0x007F75B0): RTTI base CTCActivationReceptorBase, vftable 0x012413EC. Method names and
// signatures: Ego_r.pdb and FableWin.pdb. Only the receptor overrides are declared; members are not modelled (no size assertion).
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
class CTCActivationReceptorCreatureGenerator : public CTCActivationReceptorBase {
public:
    virtual void Activate();                                             // 28 0x007F7650
    virtual void Deactivate();                                           // 29 0x007F75B0
    virtual bool SetSelfTriggeringIfTriggerPresent();                    // 30 0x004DE65D
};
#endif
