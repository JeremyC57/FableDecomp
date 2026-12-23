// Leaf: ?Clone@CGameNavigatorManagerExternalInterface@@UBEPAVCNavigatorManagerExternalInterface@@XZ
// CGameNavigatorManagerExternalInterface::Clone() -- heap copy of this 8-byte interface object (vtable + world pointer)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AB210, length 35 bytes.
// Callees: operator new @ 0x00BFEA1A. Vtable 0x01238C58 (CGameNavigatorManagerExternalInterface slot 2 = this function).
// Shape: `new CGameNavigatorManagerExternalInterface(*this)` with the implicit copy constructor inlined (vtable store, World copy)
// under operator new's null test. Layout from the PDB (size 8: vptr, CWorld* World).
// Class: engine/CGameNavigatorManagerExternalInterface.h. Its table is retail's 0x01238C58: slot 0 the deleting destructor 0x004A9260, slot 1
//   GetNavigationInformation 0x006B2960, slot 2 this function.
#include "engine/CGameNavigatorManagerExternalInterface.h"

// Naming (N3 S1_LV2): Ego_r + FableWin ?Clone@CGameNavigatorManagerExternalInterface@@UBEPAVCNavigatorManagerExternalInterface@@XZ (the base-typed
// return of the virtual).
CNavigatorManagerExternalInterface* CGameNavigatorManagerExternalInterface::Clone() const
{
    return new CGameNavigatorManagerExternalInterface(*this);
}
