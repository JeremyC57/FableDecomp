// NUISystem::CClickable::CClickable(const CClickable& other) -- copy constructor: copy the hoverable base, start a fresh clickable (click states and
//   flags cleared, no click action lists) and reload its data from the def.
// Leaf: ??0CClickable@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe @ 0x0055B4C0, 96 bytes, thiscall `ret 4`.
// Identity (proven): stores CClickable's three vtables 0x0124BD2C / 0x0124BD08 / 0x0124BD00 (RTTI NUISystem::CClickable, direct base CHoverable) after
//   CHoverable's copy constructor 0x0055BA80; Ego_r.pdb holds exactly two CClickable constructors, (long) = 0x0055B460 (landed, over CHoverable(long)
//   0x0055BA20) and this one.
// Shape: the base copy, the three vptrs, the eight members zeroed from one register in declaration order (the bools through al), GetDataFromDef().
//   InputDelay / LastInputTime are left to the def load.
// Layout: CClickable members at Ego_r.pdb offset - 0x30: StateBeforeLeftClicked +0x16C, WasLeftClicked +0x170, PActionsOnLeftClicked +0x174,
//   PActionsOnLeftHeld +0x178, PActionsOnLeftUnclicked +0x17C, StateBeforeRightClicked +0x180, WasRightClicked +0x184, PActionsOnRightClicked +0x188,
//   InputDelay +0x18C, LastInputTime +0x190 (size 0x194).
#include "engine/NUISystem_CClickable.h"
namespace NUISystem {
CClickable::CClickable(const CClickable& other)
    : CHoverable(other)
    , StateBeforeLeftClicked(0)
    , WasLeftClicked(false)
    , PActionsOnLeftClicked(0)
    , PActionsOnLeftHeld(0)
    , PActionsOnLeftUnclicked(0)
    , StateBeforeRightClicked(0)
    , WasRightClicked(false)
    , PActionsOnRightClicked(0)
{
    GetDataFromDef();
}
}
