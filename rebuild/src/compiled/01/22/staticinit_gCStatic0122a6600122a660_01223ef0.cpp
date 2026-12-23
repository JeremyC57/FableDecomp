// `dynamic initializer for '(anonymous namespace)::GFontPixelLookupTable'' (0x013C5A88): the constructor folds to static zero data, then registers the
//   destructor thunk 0x0122A660 with _atexit 0x004012BC.
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01223EF0, 12 bytes
// Name of the static: DESCRIPTIVE, the landed name of 0x013C5A88 (descriptive_names.tsv).
// Initializer / atexit pair unit (form of the landed 0x0121A3B0 / 0x01228BF0): the unit defines the real static, so its `_$E2` is the
//   thunk row 0x0122A660. The former generated stand-in class and object are gone.
#define FABLE_RETAIL_CARRAY
#include "engine/CArray.h"

namespace { CArray<unsigned char> GFontPixelLookupTable; }   // 0x013C5A88 (descriptive)
