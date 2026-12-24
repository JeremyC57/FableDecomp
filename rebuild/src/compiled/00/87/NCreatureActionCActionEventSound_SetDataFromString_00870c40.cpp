// NCreatureAction::CActionEventSound::SetDataFromString(const CCharString&) -- takes no data; returns false
// Leaf: ?SetDataFromString@CActionEventSound@NCreatureAction@@MAE_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00870C40, 5 bytes, thiscall; slot 4 of the class table 0x0125C11C.
// Name: Ego_r.pdb and FableWin.pdb. The row had an int argument and no namespace.
#include "engine/NCreatureActionEvents.h"

namespace NCreatureAction {
bool CActionEventSound::SetDataFromString(const CCharString&)
{
    return false;
}
}
