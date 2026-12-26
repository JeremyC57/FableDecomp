// CJoystickDX::CJoystickDX(CInputManagerDX& inputManager, bool exclusiveMode) -- DirectInput joystick constructor: the CJoystick base, zeroed axes, the default axis ranges (0x5556..0xaaaa), no device yet, the owning DX input manager, then SetExclusiveMode
// Leaf: ??0CJoystickDX@@QAE@AAVCInputManagerDX@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB7850, length 114 bytes.
// Callees: CJoystick::CJoystick(CInputManager*, bool) @ 0x009E43B0, CJoystickDX::SetExclusiveMode(bool) @ 0x00AB6DE0 (a virtual
// called from the constructor, so bound statically).
// Model: the PDB member order of CJoystickDX (XAxis, YAxis, XAxis2, YAxis2, XAxisMin, XAxisMax, YAxisMin, YAxisMax, DJoystick,
// Acquired, InputManagerDX) at retail offsets: the retail CJoystick base is 0xd18 bytes (its STLport list is 4 bytes), so
// every member sits 8 below engine/CJoystickDX.h (XAxis +0xd18 ... InputManagerDX +0xd40); the header's own +0xd18/+0xd1c
// "retail-only longs" are XAxis/YAxis. Vtable 0x0129EA7C.
// Shape: body assignments in retail's store order (manager, device, ranges, axes; initialisers would store in declaration
// order); VC keeps 0, 0x5556 and 0xaaaa in registers and schedules the 0xaaaa stores ahead of the vtable store.
// Thin row: the function stands in the unit of 0x00AB6A90, which writes the class table; no code of its own here.
#include "../src/compiled/00/ab/CJoystickDX_CJoystickDX_00ab6a90.cpp"
