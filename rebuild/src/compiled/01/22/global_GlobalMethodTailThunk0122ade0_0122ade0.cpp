// `dynamic atexit destructor for 'g_soundSystemLock'' -- destroys the static g_soundSystemLock at exit
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122ADE0, 10 bytes: the `_$E2` that the initializer row 0x01224B20 registers with _atexit.
// Name: the function is compiler-generated; the static is named in the initializer row.
// Initializer / atexit pair unit (the form of 0x0122A9E0, kit P4B_EP9): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit: it includes that file and has no code of its own. Was a stand-in (?GlobalMethodTailThunk_0122ade0@@YIXXZ).
#include "../src/compiled/01/22/staticinit_gCStatic00c1c8100143bb14_01224b20.cpp"
