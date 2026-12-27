// `dynamic atexit destructor for 'GDefStringTable'' -- destroys the static GDefStringTable at exit
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A780, 10 bytes: the `_$E2` that the initializer row 0x012240A0 registers with _atexit.
// Name: Ego_r.pdb lib_definition_string.obj and FableWin.pdb have `dynamic atexit destructor for 'GDefStringTable''.
// Initializer / atexit pair unit (the form of 0x0122A9E0, kit P4B_EP9): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit: it includes that file and has no code of its own. Was a stand-in (?GlobalMethodTailThunk_0122a780@@YIXXZ).
#include "../src/compiled/01/22/staticinit_GDefStringTable_012240a0.cpp"
