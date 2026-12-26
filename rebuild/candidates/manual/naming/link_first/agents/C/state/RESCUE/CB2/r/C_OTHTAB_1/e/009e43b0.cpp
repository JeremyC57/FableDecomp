// CJoystick::CJoystick(CInputManager& inputManager, bool exclusiveMode) -- base joystick constructor: vtable, the 64 stored input events, the owning input manager, an empty STLport list of maintained events, zero event counters and the exclusive-mode flag
// Leaf: ??0CJoystick@@QAE@AAVCInputManager@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E43B0, length 101 bytes.
// Label correction: the catalog's "CJoystickDX::Constructor" is the base class: the body stores CJoystick's vtable 0x0129C0EC
// and is called first by the CJoystickDX constructor @ 0x00AB7850 (which then stores 0x0129EA7C).
// Callees: CInputEvent::CInputEvent() @ 0x00A04410 (manifest "CDefaultEngineMemoryInit" is propagated), malloc @ 0x00BFEA0E
// (the 0x40-byte list sentinel: CMaintainedEvent is 56 bytes + the two links).
// Model: engine/CJoystick.h for EventStore (+4, 64 x 0x34), InputManager (+0xd04) and ExclusiveMode (+0xd08); retail's STLport
// list is one node pointer (+0xd0c), so NoStoredEvents / NoEventScansRunning sit at +0xd10 / +0xd14 (PDB +0xd18 / +0xd1c).
// Shape: the event array is the inlined `dec ebx ; jne` vector-constructor loop; the list is a member object whose inline
// constructor nulls the node, mallocs it and links it to itself; the flag is assigned in the body (stored last).
#define FABLE_RETAIL_VT_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_TYPED_MEMBERS
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#include "stlport/fable_containers.h"
#include "engine/CJoystick.h"

CJoystick::CJoystick(CInputManager& manager, bool exclusive)
    : InputManager(manager), NoStoredEvents(0), NoEventScansRunning(0)
{
    ExclusiveMode = exclusive;
}
