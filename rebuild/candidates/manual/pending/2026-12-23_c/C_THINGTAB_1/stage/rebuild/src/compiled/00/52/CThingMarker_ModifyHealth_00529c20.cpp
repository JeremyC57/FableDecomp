// CThingMarker::ModifyHealth(float, bool) -- empty: a marker has no health to change.
// Leaf: ?ModifyHealth@CThingMarker@@UAEXM_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00529C20, 3 bytes, `ret 8`. Slot 59 (+0xEC) of the class table 0x01245524; the name is in both PDBs,
//   which have the function in thing_manager.obj beside the deleting destructor of the class, not in thing_marker.obj.
// Thin row: the body stands in the class; the file of 0x0052AD00, which writes the class table, gives the function.
#include "../src/compiled/00/52/CThingMarker_Alloc_0052ad00.cpp"
