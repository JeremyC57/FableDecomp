// Leaf: ?InitialActivate@CTCCreatureModeManager@@MAEXXZ
// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
extern "C" void ForwardTarget_0073afc0();class CTCCreatureModeManager : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCCreatureModeManager();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
protected:
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnCreate();
    virtual void InitialActivate();
private:
};

void CTCCreatureModeManager::InitialActivate()
{ ForwardTarget_0073afc0(); }
