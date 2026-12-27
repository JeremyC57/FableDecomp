// CKeyboardDX::`scalar deleting destructor'(unsigned int flags) -- this class's vtable (0x0129EA60), the DirectInput keyboard (+0x3418) unacquired (COM slot 8) and released (slot 2), then CKeyboard's destructor (0x00A66990: its vtable, the maintained-event list) and the flag-tested operator delete
// Leaf: ??_GCKeyboardDX@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB6A50, length 64 bytes.
// Callees: the device's COM slots (no null test), ~CKeyboard @ 0x00A66990 (labelled "CBase_Destructor_Helper"), operator delete @ 0x00BFE9BC. Vtable slot 0. Shape: the device load before the vtable store, `this` in esi, `ret 4`.
// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
// Thin row: the function stands in the unit of 0x00AB5FC0, which writes the class table; no code of its own here.
#include "../src/compiled/00/ab/CKeyboardDX_CKeyboardDX_00ab5fc0.cpp"
