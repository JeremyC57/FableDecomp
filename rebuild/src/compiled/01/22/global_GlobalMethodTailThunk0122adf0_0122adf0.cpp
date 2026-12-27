// `dynamic atexit destructor for 'g_DefaultAllocator'' -- destroys the static g_DefaultAllocator at exit
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122ADF0, 10 bytes: the `_$E2` that the initializer row 0x01224B40 registers with _atexit.
// Name: the function is compiler-generated; the static is named in the initializer row.
// Initializer / atexit pair unit (the form of 0x0122A9E0, kit P4B_EP9): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit: it includes that file and has no code of its own. Was a stand-in (?GlobalMethodTailThunk_0122adf0@@YIXXZ).
#include "../src/compiled/01/22/staticinit_gDefaultAllocator0143bb34_01224b40.cpp"
