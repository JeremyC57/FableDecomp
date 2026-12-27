// `dynamic atexit destructor for 'UNKNOWN_THREAT_OPINION_SOURCE'' -- destroys the static UNKNOWN_THREAT_OPINION_SOURCE at exit
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229250, 10 bytes: the `_$E2` that the initializer row 0x0121DFE0 registers with _atexit.
// Name: Ego_r.pdb tc_opinion_of_hero.obj and FableWin.pdb have `dynamic atexit destructor for 'UNKNOWN_THREAT_OPINION_SOURCE''.
// Initializer / atexit pair unit (the form of 0x0122A9E0, kit P4B_EP9): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit: it includes that file and has no code of its own. Was a stand-in (?GlobalMethodTailThunk_01229250@@YIXXZ).
#include "../src/compiled/01/21/staticinit_UNKNOWNTHREATOPINIONSOURCE_0121dfe0.cpp"
