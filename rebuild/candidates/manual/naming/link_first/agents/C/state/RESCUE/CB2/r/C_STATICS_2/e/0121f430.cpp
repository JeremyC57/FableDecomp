// `dynamic initializer for 'CTCAvoidRegionExit::DistMap'' (0x013BAF00) -- builds the empty STLport map (header node from malloc); registers the exit destructor 0x01229E80 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121F430, 60 bytes.
// Name: Ego_r.pdb tc_avoid_region_exit.obj and FableWin.pdb have `dynamic initializer for 'CTCAvoidRegionExit::DistMap''; second source: the landed 0x007E9250 and 0x007E9460 of the class use it (kit E4_STATICS_1).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_AVOID_REGION_FRAME_PASS29
#include "engine/CTCAvoidRegionExit.h"

std::map<CThing*, float> CTCAvoidRegionExit::DistMap;   // 0x013BAF00
