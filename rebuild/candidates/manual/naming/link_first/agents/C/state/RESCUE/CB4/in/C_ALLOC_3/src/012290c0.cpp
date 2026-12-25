// `dynamic atexit destructor for 'CAnimationEntry::RegisteredComponentsByToken'' -- destroys the static map CAnimationEntry::RegisteredComponentsByToken at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x012290C0, 84 bytes: the `_$E2` that the initializer row 0x0121AE40 registers with _atexit. The inline
//   ~_Rb_tree: clear() (_M_erase 0x005E1F30 from the root, the header linked to itself, the count zeroed), then the header node to free 0x00BFEA14.
// Initializer / atexit pair unit: VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit: it includes that file and has no code of its own.
#include "../src/compiled/01/21/staticinit_gtree013b8c1c_0121ae40.cpp"
