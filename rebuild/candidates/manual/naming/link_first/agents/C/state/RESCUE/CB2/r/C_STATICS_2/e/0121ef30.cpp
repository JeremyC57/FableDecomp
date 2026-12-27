// `dynamic initializer for 'DoorTypeSymbolMap'' (0x013BADB4) -- constructs the symbol map; registers the exit destructor 0x01229B20 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121EF30, 22 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb have `dynamic initializer for 'DoorTypeSymbolMap'' (tc_hero_centre_door_marker.obj); second source: the landed 0x0077F510 GetDoorTypeSymbolMap loads it from thing_def.h.
#define FABLE_RETAIL_CSYMBOLMAP
#include "engine/CSymbolMap.h"

namespace {
CSymbolMap DoorTypeSymbolMap;   // 0x013BADB4; in an unnamed namespace in all three PDBs
}
