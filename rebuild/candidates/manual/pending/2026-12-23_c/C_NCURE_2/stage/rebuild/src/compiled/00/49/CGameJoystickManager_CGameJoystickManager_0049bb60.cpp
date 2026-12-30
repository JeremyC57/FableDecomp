// CGameJoystickManager::CGameJoystickManager() -- CBase root, then the main-player joystick device number (+4) and its "set" flag (+8) zeroed, then the vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049BB60, length 26 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0. Vtable 0x01238B54 (CGameJoystickManager, rtti-vtables.tsv).
// Shape: the two zero stores sit BEFORE the vtable store, so they are plain initialiser-list members (member objects with
// inline constructors would be scheduled after it). The class is the polymorphic
// form of engine/CGameJoystickManager.h.
// Leaf: ??0CGameJoystickManager@@QAE@XZ
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_BASE
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_VIRTUAL_DTOR
#include "engine/CGameJoystickManager.h"

CGameJoystickManager::CGameJoystickManager()
    : MainPlayerJoystickDeviceNumber(0), MainPlayerJoystickDeviceNumberSet(false)
{
}