// CAIBrain::SuspendableProcess() -- update the active state group unless it has terminated, with UpdatingStateGroup set around the call
// Leaf: ?SuspendableProcess@CAIBrain@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088B7A0, 34 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callee: CAIStateGroupBase::UpdateMain 0x008FCF30.
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_UPDATEMAIN
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

void CAIBrain::SuspendableProcess()
{
    if (!PActiveStateGroup->IsTerminated()) {
        UpdatingStateGroup = true;
        PActiveStateGroup->UpdateMain();
        UpdatingStateGroup = false;
    }
}
