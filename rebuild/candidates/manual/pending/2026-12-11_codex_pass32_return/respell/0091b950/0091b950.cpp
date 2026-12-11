// STLport std::list<CTCPerceiveThing*> in the seek-perceived-thing translation unit.
// Leaf: ?insert@?$list@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@QAE?AU?$_List_iterator@PAVCTCPerceiveThing@@U?$_Nonconst_traits@PAVCTCPerceiveThing@@@std@@@2@U32@ABQAVCTCPerceiveThing@@@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"

class CTCPerceiveThing;
typedef CTCPerceiveThing* T;
typedef std::allocator<T> A;
template std::list<T>::iterator std::list<T>::insert(std::list<T>::iterator,T const&);
