// std::vector<std::pair<float, CAnimationEntry const *> >::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@MPBVCAnimationEntry@@@std@@V?$allocator@U?$pair@MPBVCAnimationEntry@@@std@@@2@@std@@IAEXPAU?$pair@MPBVCAnimationEntry@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00755350, 259 bytes, thiscall `ret 14h`.
// Identity (proven): called by CTCLook::UpdateTurningAnims 0x00754050 for its table of turning animations.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CAnimationEntry.h; it had a vector of its own.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CAnimationEntry.h"
template void std::vector<std::pair<float, CAnimationEntry const *>, std::allocator<std::pair<float, CAnimationEntry const *> > >::_M_insert_overflow(std::pair<float, CAnimationEntry const *> *, std::pair<float, CAnimationEntry const *> const &, std::__false_type const &, unsigned int, bool);
