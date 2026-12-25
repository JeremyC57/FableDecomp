#ifndef FABLE_ENGINE_CTCSTEALABLEITEMLOCATION_H
#define FABLE_ENGINE_CTCSTEALABLEITEMLOCATION_H
// CTCStealableItemLocation: base and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
class CTCStealableItemLocation : public CTCBase {
// Every virtual function of the class, in the order of the FableWin.pdb class record.
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
 public:   // vtable 0x0123C65C
    float RadiusToBeWithin;                         // +0x0c
    float RadiusToTakeItemsBackTo;                  // +0x10
    CTCStealableItemLocation(CThing& thing);
};
#endif
