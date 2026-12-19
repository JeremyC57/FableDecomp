// CGameCameraManager::UpdateObservedThingInBuilding() -- when the current mode is interruptable (or a mode is pending), push the building camera mode once the observed thing is alive inside a live building, or remove it once it is not
// Leaf: ?UpdateObservedThingInBuilding@CGameCameraManager@@AAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069B650, length 152 bytes (+ int3 padding).
// Callees: IsCameraModeInterruptable(CCountedPointer<const NCameraModes::CBase>) @ 0x00697A50 (static `__stdcall`, by-value copy built in
// its argument slot), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times, on PObservedThing), GetPBuildingThingOccupying(CThing*)
// @ 0x006989D0 (`__fastcall`), PushBuildingCameraMode @ 0x0069AD10 and RemoveBuildingCameraMode @ 0x0069B610 (landed) as sibling tail jumps.
// Layout: retail CGameCameraManager as the landed UpdateObservedThingInMelee 0x0069AC30 (CurrentMode +0x98, PendingMode +0xa0,
// ObservedThingInBuilding +0xaa) with PObservedThing +0x100.
// Shape: the twin of UpdateObservedThingInMelee: early return unless interruptable or pending, then the alive tests of the thing and
// of its building in one `&&` chain; ObservedThingInBuilding read in each arm.
#include "engine/CThing.h"
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL   // CThingBuilding : CThingGameObject : CThingPhysical : CThing (the retail chain; NF70 q10752)
#include "engine/CThingBuilding.h"
namespace NCameraModes { const CThingBuilding* __fastcall GetPBuildingThingOccupying(const CThing& thing); }   // 0x006989D0: Ego_r.pdb ?GetPBuildingThingOccupying@NCameraModes@@YIPBVCThingBuilding@@ABVCThing@@@Z (NF70 q10752)

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


namespace NCameraModes { class CBase; }
#include "engine/CCountedPointer.h"

// CX1 (link-first group 3): 0x00697A50 is the file-static Ego_r.pdb / FableWin.pdb
//   ?IsCameraModeInterruptable@?A0x..@@YI_NV?$CCountedPointer@$$CBVCBase@NCameraModes@@@@@Z (the target row defines it in an unnamed namespace; the by-value
//   counted pointer goes on the stack and the callee pops it, so the call bytes are unchanged).
namespace { bool __fastcall IsCameraModeInterruptable(CCountedPointer<const NCameraModes::CBase> mode); }   // 0x00697A50
class CGameCameraManager { public:
    void*         __vftable;                                // +0x00
    unsigned char _pad04[0x94];                             // +0x04
    CCountedPointer<NCameraModes::CBase> CurrentMode;       // +0x98
    CCountedPointer<NCameraModes::CBase> PendingMode;       // +0xa0
    bool          NewAutoMode;                              // +0xa8
    bool          ObservedThingInMelee;                     // +0xa9
    bool          ObservedThingInBuilding;                  // +0xaa
    unsigned char _padab[0x55];                             // +0xab
    CIntelligentPointer<CThing> PObservedThing;                 // +0x100
    void PushBuildingCameraMode();                          // 0x0069AD10
    void RemoveBuildingCameraMode();                        // 0x0069B610
    private:
    void UpdateObservedThingInBuilding();
    public:
};

void CGameCameraManager::UpdateObservedThingInBuilding()
{
    if (!IsCameraModeInterruptable(reinterpret_cast<const CCountedPointer<const NCameraModes::CBase>&>(CurrentMode)) && PendingMode.Data == 0)
        return;
    const CThingBuilding* building;
    if (PObservedThing.Get() && !PObservedThing.Get()->IsDead()
        && (building = NCameraModes::GetPBuildingThingOccupying(*PObservedThing.Get())) != 0 && !building->IsDead()) {
        if (!ObservedThingInBuilding)
            PushBuildingCameraMode();
    } else {
        if (ObservedThingInBuilding)
            RemoveBuildingCameraMode();
    }
}