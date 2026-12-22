// std::pair<const EActionRegisteredType, CCountedPointer<CCreatureActionBase> >::~pair() -- release the counted action
// Leaf: ??1?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00695D90, 49 bytes, thiscall, speed mode.
// Identity: FableWin.pdb has this instance; called eleven times by CCreatureActionBase::StatRegisterClass 0x006F5C10 for the value_type temporaries.
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/EActionRegisteredType.h"
class CCreatureActionBase;

typedef std::pair<const EActionRegisteredType, CCountedPointer<CCreatureActionBase> > TRegisteredAction;
namespace {   // Fidelity: scaffolding, not retail (emits the implicit destructor as this row's COMDAT)
void EmitRegisteredActionDestructor(TRegisteredAction* p)
{
    p->TRegisteredAction::~TRegisteredAction();
}
}
