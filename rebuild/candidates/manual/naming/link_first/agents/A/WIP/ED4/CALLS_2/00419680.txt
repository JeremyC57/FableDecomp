// CBulletTimeManager::IsBulletTimeActive() const -- bullet time is on if overridden or any bullet-time source is registered
// Leaf: ?IsBulletTimeActive@CBulletTimeManager@@QBE_NXZ
// Retail: Fable.exe @ 0x00419680, 23 bytes; Ego_r.pdb / FableWin.pdb ?IsBulletTimeActive@CBulletTimeManager@@QBE_NXZ.
// The body is in the class (engine/CBulletTimeManager.h): both PDBs have it in main_game_component.obj, the class's own functions in bullet_time_manager.obj, and Fable.exe
//   expands it at 0x005DC260, 0x0073A6B1 and 0x007EA302. So this row emits the pick-any copy (kit E4_CALLS_2; was a strong definition on a row-local class).
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#include "engine/CBulletTimeManager.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; the form of 0x008C3510)
typedef bool (CBulletTimeManager::*IsBulletTimeActivePtr)() const;
IsBulletTimeActivePtr AddressOfIsBulletTimeActive() { return &CBulletTimeManager::IsBulletTimeActive; }
}
