// Leaf: ?OnDie@CTCExplodingObject@@UAEXXZ
// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
extern "C" void ForwardTarget_00750dd0();class CTCExplodingObject : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCExplodingObject();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
    virtual void OnDie();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
private:
};

void CTCExplodingObject::OnDie()
{ ForwardTarget_00750dd0(); }
