// NCreatureAction::CActionEventShot::SetDataFromString(const CCharString&) -- takes no data; returns true
// Leaf: ?SetDataFromString@CActionEventShot@NCreatureAction@@MAE_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00870C80, 5 bytes, thiscall; slot 4 of the class table 0x0125C13C.
// Name: Ego_r.pdb and FableWin.pdb. The row had an int argument and no namespace.
#include "engine/NCreatureActionEvents.h"

namespace NCreatureAction {
bool CActionEventShot::SetDataFromString(const CCharString&)
{
    return true;
}
}
