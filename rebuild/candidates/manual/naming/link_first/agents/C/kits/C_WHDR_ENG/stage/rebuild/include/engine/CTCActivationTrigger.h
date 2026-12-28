#ifndef FABLE_ENGINE_CTCACTIVATIONTRIGGER_H
#define FABLE_ENGINE_CTCACTIVATIONTRIGGER_H
#ifdef FABLE_RETAIL_CTCACTIVATIONTRIGGER_PASS32
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
class CTCActivationReceptorBase;
class CTCActivationTrigger : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_ACTIVATION_TRIGGER; }
#ifdef FABLE_RETAIL_CTCACTIVATIONTRIGGER_SETRECEPTOR
    void SetPTCReceptor(CTCActivationReceptorBase* receptor);            // 0x0077B070 (Ego_r.pdb)
#endif
    bool IsActivated() const { return Activated; }
protected:
#ifdef FABLE_RETAIL_CTCACTIVATIONTRIGGER_ONSERIALISE
    // F1-H1 opt-in (row 0x0077B0D0): Ego_r.pdb + FableWin.pdb ?OnSerialise@CTCActivationTrigger@@MAEXAAVCPersistContext@@_N@Z, the override of
    // CTCBase slot 1 (retail vtable 0x0123BBAC slot 1 = 0x0077B0D0; no new slot). Declaration only.
    virtual void OnSerialise(class CPersistContext& context, bool);      // 0x0077B0D0
#endif
    CTCActivationReceptorBase* PTCReceptor;
#ifdef _MSC_VER
    unsigned __int64 ReceptorUID;
#else
    unsigned long long ReceptorUID;
#endif
    bool Activated;
};
#endif
#endif
