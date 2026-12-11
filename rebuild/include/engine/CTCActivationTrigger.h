#ifndef FABLE_ENGINE_CTCACTIVATIONTRIGGER_H
#define FABLE_ENGINE_CTCACTIVATIONTRIGGER_H
#ifdef FABLE_RETAIL_CTCACTIVATIONTRIGGER_PASS32
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
class CTCActivationReceptorBase;
class CTCActivationTrigger : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_ACTIVATION_TRIGGER; }
    bool IsActivated() const { return Activated; }
protected:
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
