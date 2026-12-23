// CASoundBank::IsCriteriaRegistered(const CCharString&) const -- the base bank knows no sound texts
// Leaf: ?IsCriteriaRegistered@CASoundBank@@UBE_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BD20, 5 bytes, thiscall. Slot 9 of the table 0x0129C9AC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 9).
#include "engine/CASoundBank.h"

bool CASoundBank::IsCriteriaRegistered(const CCharString&) const
{
    return false;
}
