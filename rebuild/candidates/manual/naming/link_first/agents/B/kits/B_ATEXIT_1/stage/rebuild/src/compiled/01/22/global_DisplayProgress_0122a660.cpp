// `dynamic atexit destructor for '(anonymous namespace)::GFontPixelLookupTable'' -- destroys the static (0x013C5A88) at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A660, 17 bytes (the `_$E2` the initializer row 0x01223EF0 registers with _atexit).
// Name of the static: DESCRIPTIVE, the landed name of 0x013C5A88 (descriptive_names.tsv).
// Initializer / atexit pair unit (form of the landed 0x01228BF0): VC7.1 emits a static's atexit destructor only in the unit that defines
//   the static, so this row is an Option S thin row of the initializer: it includes that file and has no code of its own.
#include "../src/compiled/01/22/staticinit_gCStatic0122a6600122a660_01223ef0.cpp"
