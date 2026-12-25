// CJoystickDX::`scalar deleting destructor'(unsigned int flags) -- this class's vtable (0x0129EA7C), the device (+0xd38) unacquired (COM slot 8), released (slot 2) and cleared when present, then CJoystick's destructor (0x009E4420: its vtable, the maintained-event list) and the flag-tested operator delete
// Leaf: ??_GCJoystickDX@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB7950, length 76 bytes.
// Callees: the device's COM slots, ~CJoystick @ 0x009E4420 (labelled "JoystickGui_Destructor"), operator delete @ 0x00BFE9BC. Vtable slot 9. Shape: the device load before the vtable store, `this` in esi, `ret 4`.
// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
// Thin row: the function stands in the unit of 0x00AB6A90, which writes the class table; no code of its own here.
#include "../src/compiled/00/ab/CJoystickDX_CJoystickDX_00ab6a90.cpp"
