// std::_List_iterator_base::_M_decr(): `this->node = this->node->prev;`. __fastcall this=ecx.
// Leaf: ?_M_decr@_List_iterator_base@std@@QAEXXZ
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"

extern void (std::_List_iterator_base::* const ListIteratorBase_Decr)() = &std::_List_iterator_base::_M_decr;     // Fidelity: scaffolding, not retail: makes the compiler write the inline member
