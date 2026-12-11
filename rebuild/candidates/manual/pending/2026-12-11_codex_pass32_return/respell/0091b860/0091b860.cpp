// STLport std::list<CTCPerceiveThing*> in the seek-perceived-thing translation unit.
// Leaf: ?clear@?$_List_base@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@QAEXXZ
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"

class CTCPerceiveThing;
typedef CTCPerceiveThing* T;
typedef std::allocator<T> A;
template void std::_List_base<T, A>::clear();
