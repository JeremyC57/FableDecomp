// CASoundBank::IsAtmosBank() const -- the base bank is no atmosphere bank
// Leaf: ?IsAtmosBank@CASoundBank@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BD30, 3 bytes, thiscall. Slot 10 of the table 0x0129C9AC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 10).
#include "engine/CASoundBank.h"

bool CASoundBank::IsAtmosBank() const
{
    return false;
}
