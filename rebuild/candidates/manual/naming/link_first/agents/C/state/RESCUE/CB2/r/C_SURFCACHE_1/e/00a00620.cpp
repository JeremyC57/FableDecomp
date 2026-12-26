// CManagedTexture::`scalar deleting destructor'(unsigned int) -- the deleting destructor in the only slot of the class table 0x0129C880
// Leaf: ??_GCManagedTexture@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A00620, 30 bytes, thiscall, `ret 4`: ~CManagedTexture 0x00A69E20, then operator delete when bit 0 of the argument is set.
// Thin row: the function has no code of its own here. It is a COMDAT of the object of 0x00B2D9F0 CEngineSurfaceCompositionManager::UpdateDiskCache, byte for byte and with the
//   same relocations as in Fable.exe. That object stores the class table. The row was a thin row of 0x00A00600, which is a thin row of the same file now.
#include "../src/compiled/00/b2/CEngineSurfaceCompositionManager_UpdateDiskCache_00b2d9f0.cpp"
