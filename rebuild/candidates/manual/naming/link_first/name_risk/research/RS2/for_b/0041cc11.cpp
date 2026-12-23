// Leaf: ?ProcessEvent@CControllerDisconnect@NUISystem@@UAEXW4EEvent@2@@Z
// Empty member hook. __fastcall this=ecx.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
namespace NUISystem { enum EEvent; }
namespace NUISystem { 
struct CControllerDisconnect : public NUISystem::CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
  };
}namespace NUISystem {

void CControllerDisconnect::ProcessEvent(NUISystem::EEvent a0)
{}

}