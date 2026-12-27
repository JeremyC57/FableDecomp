// `dynamic initializer for 'AttitudeSymbols'' (0x013B8A54) -- constructs the symbol map; registers the exit destructor 0x01228DD0 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121A630, 22 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb have `dynamic initializer for 'AttitudeSymbols'' (creature_attitude.obj); second source: the landed 0x004CDC40 and 0x004CDB10 look attitudes up in it.
#define FABLE_RETAIL_CRCSYMBOLMAP_ADDSYMBOL_PASS32
#define FABLE_RETAIL_CCRCSYMBOLMAP_CTOR
#include "engine/CCRCSymbolMap.h"

namespace {
CCRCSymbolMap AttitudeSymbols;   // 0x013B8A54
}
