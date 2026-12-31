// std::__unguarded_linear_insert(pair<unsigned long, C3DDummyObject>* last, pair<unsigned long, C3DDummyObject> val, CKeyPairCompareLess comp) -- insertion-sort inner step without a lower bound check for the dummy-object table: shift every larger entry up one slot and drop the value into the gap
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@KVC3DDummyObject@@@std@@U12@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@std@@YIXPAU?$pair@KVC3DDummyObject@@@0@U10@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A31320, 55 bytes, `ret 3Ch` (__fastcall: last in ecx, the 0x38-byte value
//   and the empty comparator on the stack).
// Identity: called from the landed std::__linear_insert 0x00A33800 (which names it); the catalog's
//   "_Copy_impl<CDegradableInfo*,CDegradableInfo*>" is propagated. Element: pair<unsigned long, C3DDummyObject> (0x38
//   bytes; Ego_r.pdb C3DDummyObject = CMatrix3x4 Transform + long BoneIndex), ordered by the unsigned key (`jb`).
// Shape: SGI `next = last; --next; while (comp(val, *next)) { *last = *next; last = next; --next; } *last = val;` -- the
//   key of val stays in edx, every assignment is the implicit 14-dword `rep movsd` (last kept in edi, the source in esi),
//   the final one copies from val's argument slot (`lea esi,[esp+0Ch]`).
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "engine/C3DDummyObject.h"
#include "engine/CVectorMap.h"

template void FABLE_STLP_FASTCALL std::__unguarded_linear_insert(
    std::pair<unsigned long, C3DDummyObject>*, std::pair<unsigned long, C3DDummyObject>, CKeyPairCompareLess<unsigned long, C3DDummyObject>);
