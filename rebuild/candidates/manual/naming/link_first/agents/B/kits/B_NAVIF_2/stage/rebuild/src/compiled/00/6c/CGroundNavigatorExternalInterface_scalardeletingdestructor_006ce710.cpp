// CGroundNavigatorExternalInterface::`scalar deleting destructor'(unsigned int) -- calls the destructor, then operator delete when bit 0 of the flag is set
// Leaf: ??_GCGroundNavigatorExternalInterface@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CE710, 30 bytes, `ret 4`.
// Vtable: CGroundNavigatorExternalInterface 0x0125EC9C (RTTI), slot 23. Callees: ~CGroundNavigatorExternalInterface 0x006CDD50, operator delete.
// B_NAVIF_2 (2026-12-22): the compiler emits it in the file that emits the vtable, the constructor 0x006CD890, so the row is that file.
// Pick-any: the file also emits a 31-byte copy of ??_GCNavigatorExternalInterface@@UAEPAXI@Z (0x004DF532, 29 bytes in a size-optimised file); identical to the copy in 0x006CD890 at HEAD, unreached.
#include "../src/compiled/00/6c/CGroundNavigatorExternalInterface_CGroundNavigatorExternalInterface_006cd890.cpp"
