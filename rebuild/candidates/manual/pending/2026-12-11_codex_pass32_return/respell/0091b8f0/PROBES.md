# std::_List_base<CTCPerceiveThing*>::_List_base

First of the two distinct 32-byte sentinel constructors in the STLport translation unit, before the full _List_base destructor at 0091B910. The explicit base and derived pairs preserve VC7 emission order. Both constructors initialize both links and store the head, and accept the allocator reference, RET 4. Old shared LinkedList_InitializeTiny was free fastcall with three synthetic pointer arguments.
