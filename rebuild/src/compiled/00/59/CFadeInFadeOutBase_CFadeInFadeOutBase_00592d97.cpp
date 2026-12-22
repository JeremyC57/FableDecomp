// CFadeInFadeOutBase::CFadeInFadeOutBase(const CFadeInFadeOutBase&) -- memberwise copy of a fade record: Active, the two times, Closing, Opening, the two timers and the colour
// Leaf: ??0CFadeInFadeOutBase@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00592D97, 84 bytes, thiscall, `ret 4`, returns this; a frame pointer and the size-optimised module.
// Callers: the STLport helpers and members of vector<CFadeInFadeOutBase>: 0x00592FD5, 0x00593851, 0x00594880, 0x00594A73. Callees: none.
// Form: the implicit copy constructor of the shared class (both PDBs flag it as compiler-generated). The four colour bytes go through the inline CRGBColour copy
//   constructor, which gives the retail load and store order.
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CFADEINFADEOUTBASE_OPEN
#define FABLE_RETAIL_CFADEINFADEOUTBASE_NATURAL_PADDING
#pragma optimize("s", on)
#include "engine/CFadeInFadeOutBase.h"
#include "stlport/fable_containers.h"
// scaffolding, not retail: this instantiation only makes the compiler emit the constructor
template void std::_Construct<CFadeInFadeOutBase, CFadeInFadeOutBase>(CFadeInFadeOutBase*, const CFadeInFadeOutBase&);
