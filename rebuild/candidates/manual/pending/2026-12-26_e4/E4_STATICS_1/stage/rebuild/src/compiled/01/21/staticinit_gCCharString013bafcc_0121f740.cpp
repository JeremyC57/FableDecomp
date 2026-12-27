// `dynamic initializer for 'SThingNullName'' (0x013BAFCC) -- constructs the default name of a script thing; registers the exit destructor 0x0122A1C0 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121F740, 29 bytes.
// Name: Ego_r.pdb game_script_thing.obj and FableWin.pdb have `dynamic initializer for 'SThingNullName''; second source: the string "%%%NULL", and only CGameScriptThing code reads it (0x008CFF60, 0x008CFFE0) (kit E4_STATICS_1).
#include "fable_string.h"      // CCharString: ctor @ 0x0099EBF0, ~CCharString @ 0x0099EAE0

namespace {
CCharString SThingNullName("%%%NULL", -1);    // 0x013BAFCC
}
