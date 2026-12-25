// CTCPhysicsBase::DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo& info) const -- when physics debug drawing is on, fill the record from the Moving bit and five virtual functions
// Leaf: ?DrawGetPhysicsDebugInfo@CTCPhysicsBase@@UBE_NAAVCThingPhysicalDebugInfo@@@Z
// Name: slot 88 of the class table 0x0125D2C4 of CTCPhysicsBase, in the virtual function order of both PDBs.
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AFBF0, 100 bytes, thiscall, `ret 4`.
// Virtual slots called: 56 IsOnGroundSurface, 55 IsOnMeshSurface, 57 CanCollideWithThings, 60 CanInteractWithThings, 52 IsImmoveable.
// Global: GDisplayPhysicsDebug 0x013B83C5 (Ego_d.pdb and FableWin.pdb).
// Shape: stores in source order (Moving first); the virtual calls reuse esi = this.
#define FABLE_RETAIL_DISPLAY_PHYSICS_DEBUG
#define FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CThingPhysicalDebugInfo.h"
#include "engine/CTCPhysicsBase.h"

bool CTCPhysicsBase::DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo& info) const
{
    if (GDisplayPhysicsDebug) {
        info.Moving = Moving;
        info.OnGround = IsOnGroundSurface();
        info.OnMesh = IsOnMeshSurface();
        info.Collidable = CanCollideWithThings();
        info.Interactable = CanInteractWithThings();
        info.Immoveable = IsImmoveable();
        return true;
    }
    return false;
}
