// std::vector<pair<long, CAIStateGroupBase*> >::_M_insert_overflow(position, x, __false_type, fill_len, atend) -- STLport 4.6: grow the block, copy the two halves around the new elements
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@JPAVCAIStateGroupBase@@@std@@V?$allocator@U?$pair@JPAVCAIStateGroupBase@@@std@@@2@@std@@IAEXPAU?$pair@JPAVCAIStateGroupBase@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088CC20, 259 bytes.
// Caller: CVectorMap::Insert 0x0088CF20.
#include "stlport/fable_containers.h"
class CAIStateGroupBase;
typedef std::pair<long, CAIStateGroupBase*> TPair;
template void std::vector<TPair>::_M_insert_overflow(TPair*, const TPair&, const std::__false_type&, size_t, bool);
