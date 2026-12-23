// `dynamic atexit destructor for 'NSpeechGainManager::LayerResponseTimes'' -- destroys the static (0x013BABA4) at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229530, 17 bytes (the `_$E2` the initializer row 0x0121E410 registers with _atexit).
// Name of the static: Ego_d exact; Ego_r dynamic initializer, third of three in this order.
// Initializer / atexit pair unit (form of the landed 0x01228BF0): VC7.1 emits a static's atexit destructor only in the unit that defines
//   the static, so this row is an Option S thin row of the initializer: it includes that file and has no code of its own.
#include "../src/compiled/01/21/staticinit_gCStatic0122953001229530_0121e410.cpp"
