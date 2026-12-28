// CAIStateGroupBase::UpdateMain() -- run the state group's own Update (tail jump through slot 12)
// Leaf: ?UpdateMain@CAIStateGroupBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FCF30, 5 bytes.
// Name: Ego_r.pdb and FableWin.pdb; it stands between IsRunnableMain 0x008FCF10 and Terminate 0x008FCF40 in both and in Fable.exe.
//    Called by CAIBrain::SuspendableProcess 0x0088B7A0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_UPDATEMAIN
#include "engine/CAIStateGroupBase.h"

void CAIStateGroupBase::UpdateMain()
{
    Update();
}
