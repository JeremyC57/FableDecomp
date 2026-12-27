// CDynamicObjectHeapBase::RefCountedRelease() -- from now on release this heap when its last object goes, and release it at once if nothing is allocated
// Leaf: ?RefCountedRelease@CDynamicObjectHeapBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F36CA0, length 17 bytes, thiscall.
// Callers: the bodies of Free of the derived heaps in 0x00AF8xxx and 0x00B44xxx to 0x00B4Axxx, each after its own test of AllocCount and RefCountReleaseEnabled (0x00AF8763).
// Callee: Release, slot 1 of the heap's own table.
// Shape: AllocCount is read before the flag is stored; the call of slot 1 is the last step, so it is a jump.
// Thin row of the constructor 0x00F36C60 (one class, one file).
#include "../src/compiled/00/f3/CDynamicObjectHeapBase_CDynamicObjectHeapBase_00f36c60.cpp"
