// `dynamic initializer for 'DoorTypeSymbolMap'' (0x013BADB4) -- constructs the symbol map; registers the exit destructor 0x01229B20 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121EF30, 22 bytes.
// Name: Ego_r.pdb tc_hero_centre_door_marker.obj and FableWin.pdb have `dynamic initializer for 'DoorTypeSymbolMap''; second source: the landed 0x0077F510 GetDoorTypeSymbolMap loads it from thing_def.h (kit E4_STATICS_1).
#define FABLE_RETAIL_CSYMBOLMAP
#include "engine/CSymbolMap.h"

CSymbolMap DoorTypeSymbolMap;   // 0x013BADB4
