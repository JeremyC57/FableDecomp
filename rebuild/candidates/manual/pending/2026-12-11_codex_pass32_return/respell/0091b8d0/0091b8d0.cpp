// STLport std::list<CTCPerceiveThing*> in the seek-perceived-thing translation unit.
// Leaf: ?_M_create_node@?$list@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@IAEPAU?$_List_node@PAVCTCPerceiveThing@@@2@ABQAVCTCPerceiveThing@@@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"

class CTCPerceiveThing;
typedef CTCPerceiveThing* T;
typedef std::allocator<T> A;
template std::_List_node<T>* std::list<T>::_M_create_node(T const&);
