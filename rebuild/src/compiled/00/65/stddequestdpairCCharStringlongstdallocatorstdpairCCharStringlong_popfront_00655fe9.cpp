// std::deque<std::pair<CCharString,long> >::pop_front, retail 0x00655FE9
// Leaf: ?pop_front@?$deque@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@QAEXXZ
// Flags: /Os
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DEQUE_PASS22_POP
#define FABLE_RETAIL_GUILDSEAL_DEQUE_POP_PASS30
#include "fable_string.h"
#include "stlport/fable_deque.h"

template void std::deque<std::pair<CCharString, long> >::pop_front();
