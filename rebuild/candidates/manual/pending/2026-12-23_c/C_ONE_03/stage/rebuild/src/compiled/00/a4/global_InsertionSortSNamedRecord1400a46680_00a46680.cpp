// std::__insertion_sort<C3DSkeletalBoneMorph*, bool (__fastcall*)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&)>(first, last, comp) -- STLport, over 20-byte {CCharString, word, 12-byte record} records with a function-pointer comparator
// Leaf: ??$__insertion_sort@PAVC3DSkeletalBoneMorph@@P6I_NABV1@0@Z@std@@YIXPAVC3DSkeletalBoneMorph@@0P6I_NABV1@1@Z@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A46680, length 102 bytes (+ int3 padding), `ret 4`.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30; __linear_insert(first, last, value, comp) @ 0x00A46530
// (catalog "Vector_InsertConditionalShift_Decal"; it calls `comp` through a register as `__fastcall`(&value, first), then
// the copy_backward @ 0x00A45910 and CCharString::operator=).
// Shape: `if (first == last) return; for (i = first + 1; i != last; ++i) __linear_insert(first, i, *i, comp);` -- /Gr
// algorithm TU (__fastcall: first in ecx -- saved in the frame word --, last in edx, the 4-byte comparator on the stack).
// The by-value element argument is built in the argument area by the record's implicit copy constructor (`push comp ;
// sub esp,14h ; mov esi,esp`, the out-of-line CCharString copy, then the word and the 12-byte record's memberwise user
// copy through the strength-reduced i+0x10 pointer); the callee destroys it. The same element layout as this chunk's
// __uninitialized_copy 0x00A458B0 (same TU).
// Label correction: the catalog's `_Copy_impl<NPlayerTargeting::CTargetPoint*,...>` is propagated.
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include <new>
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"
template void __fastcall std::__insertion_sort<C3DSkeletalBoneMorph*, bool (__fastcall*)(C3DSkeletalBoneMorph const&, C3DSkeletalBoneMorph const&)>(C3DSkeletalBoneMorph*, C3DSkeletalBoneMorph*, bool (__fastcall*)(C3DSkeletalBoneMorph const&, C3DSkeletalBoneMorph const&));
