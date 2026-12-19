// CThing::SetCurrentThingManager -- LF1 link-first respell (group 1)
// Leaf: ?SetCurrentThingManager@CThing@@SIXAAVCThingManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C74F0
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb 0x004C90F0 public static ?SetCurrentThingManager@CThing@@SIXAAVCThingManager@@@Z (`mov [013B8A1Ch],ecx ; ret`); engine/CThing.h (FABLE_RETAIL_CTHING_SETCURRENTTHINGMANAGER) declares it here; the landed caller 0x00417747 binds it.
//   Was the stand-in `SetCurrentThingManager`.
// Fidelity: the store now names the established static ?PCurrentThingManager@CThing@@0PAVCThingManager@@A (65 landed rows) instead of the row-local data stand-in.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_SETCURRENTTHINGMANAGER
#include "engine/CThing.h"

void __fastcall CThing::SetCurrentThingManager(CThingManager& thing_manager)
{
    PCurrentThingManager = &thing_manager;
}
