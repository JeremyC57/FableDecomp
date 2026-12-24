// CTCTargetingBase::GetInterfaceType() const -- the component's interface type, 8
// Leaf: ?GetInterfaceType@CTCTargetingBase@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DDA7F, 4 bytes, thiscall; slot 21 of the class tables of CTCTargetingBase 0x01271E74, CTCTargetingAI 0x012411FC, CTCTargetingSpirit 0x012419A4 and CTCTargetingPlayer 0x0124280C.
// Name: Ego_r.pdb and FableWin.pdb.
//   None of the three derived classes has a function of this name in the PDBs. Was named after CTCTargetingAI.
#pragma optimize("s", on)   // a size-optimised unit (`push`/`pop` for the constant)
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
class C3DVector;
#include "engine/CTCTargetingBase.h"

ETCInterfaceType CTCTargetingBase::GetInterfaceType() const
{
    return TCI_TARGETING;
}
