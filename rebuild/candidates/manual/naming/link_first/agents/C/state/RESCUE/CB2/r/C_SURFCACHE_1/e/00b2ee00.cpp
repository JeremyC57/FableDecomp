// CCompositeSurfaceCache::`scalar deleting destructor'(unsigned int) -- the deleting destructor in slot 0 of the class table 0x012A116C
// Leaf: ??_GCCompositeSurfaceCache@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2EE00, 30 bytes, thiscall, `ret 4`: ~CCompositeSurfaceCache 0x00B2B910, then operator delete when bit 0 of the argument is set.
// It was a hand-written stand-in, ?ScalarDeletingDestructor@CCompositeSurfaceCache@@QAEPAXI@Z; the compiler writes the function beside the class table.
// Thin row: the function has no code of its own here. It is a COMDAT of the object of 0x00B2D9F0 CEngineSurfaceCompositionManager::UpdateDiskCache, byte for byte and with the
//   same relocations as in Fable.exe. That object stores the class table.
#include "../src/compiled/00/b2/CEngineSurfaceCompositionManager_UpdateDiskCache_00b2d9f0.cpp"
