// CTCActivationTrigger::CTCActivationTrigger(CThing& thing) -- thing-component constructor: the CTCBase base, then the members zeroed
// Leaf: ??0CTCActivationTrigger@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D43B9, 38 bytes, thiscall, `ret 4` (size-optimised module).
// Identity (proven): stores vtable 0x0123BBAC (RTTI .?AVCTCActivationTrigger@@); the zeroed members match Ego_r.pdb CTCActivationTrigger; its caller is CTCActivationTrigger::Alloc 0x004D8638.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800.
// Shape (family M095, representative 0x004D43B9): `: CTCBase(thing), PTCReceptor(0), ReceptorUID(0), Activated(false) {}` (the landed CTCGold 0x007CBDA0 model);
//   `optimize("s")`: the thing reference pushed straight from its slot.
// Header debt: engine/CTCBase.h flattens the vptr, so the base is modelled locally (as the landed CTCGold).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma optimize("s", on)
class CThing;
class CTCActivationReceptorBase;
class CTCActivationTrigger : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnTriggerActivate(bool);
    virtual void OnHitByMelee();
    virtual void OnHitByShot();
    virtual void OnKill();
    virtual bool IsComponentSerialisable() const;
    virtual void OnInitialActivate();
protected:
    virtual void OnSerialise(CPersistContext &, bool);

public:
    CTCActivationTrigger(CThing& thing);
    CTCActivationReceptorBase* PTCReceptor;              // +0x0C
    unsigned __int64 ReceptorUID;                        // +0x10
    bool Activated;                                      // +0x18
};
CTCActivationTrigger::CTCActivationTrigger(CThing& thing)
    : CTCBase(thing), PTCReceptor(0), ReceptorUID(0), Activated(false)
{
}