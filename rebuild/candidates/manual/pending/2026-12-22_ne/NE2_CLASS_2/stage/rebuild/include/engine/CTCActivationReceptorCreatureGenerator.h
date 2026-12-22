#ifndef FABLE_ENGINE_CTCACTIVATIONRECEPTORCREATUREGENERATOR_H
#define FABLE_ENGINE_CTCACTIVATIONRECEPTORCREATUREGENERATOR_H
// CTCActivationReceptorCreatureGenerator (rows 0x004DE623, 0x004DE65D, 0x004E0844, 0x007F75B0): RTTI base CTCActivationReceptorBase, vftable 0x012413EC. Method names and
// signatures: Ego_r.pdb and FableWin.pdb. Members: Ego_r.pdb, 4 bytes lower in retail (the constructor 0x004DE623
// sets both).
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#define FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#endif
#ifndef FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_VSLOTS
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_VSLOTS
#endif
#ifndef FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_CTOR_DTOR
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_CTOR_DTOR
#endif
#ifndef FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ONSERIALISE
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ONSERIALISE
#endif
#include "engine/CTCActivationReceptorBase.h"
class CTCActivationReceptorCreatureGenerator : public CTCActivationReceptorBase {
public:
    CTCActivationReceptorCreatureGenerator(CThing& thing);               // 0x004DE623
    virtual CCharString GetClassTypeName() const;                        // 22
    virtual void Activate();                                             // 28 0x007F7650
    virtual void Deactivate();                                           // 29 0x007F75B0
    virtual bool SetSelfTriggeringIfTriggerPresent();                    // 30 0x004DE65D
protected:
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x007F7600
    virtual bool Validate(CCharString&) const;                           // 17 0x007F75C0
public:
    bool TriggerOnActivate;                                              // +0x2c
    bool ActivateOnActivate;                                             // +0x2d
};
#endif
