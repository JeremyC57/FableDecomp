// Leaf: ??$_M_allocate_and_copy@PBJ@?$vector@JV?$allocator@J@std@@@std@@IAEPAJIPBJ0@Z
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"

#ifdef _MSC_VER
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
namespace std {
template<class Input, class Output>
Output FABLE_FASTCALL __uninitialized_copy(Input, Input, Output, const __true_type&);

template<class T, class Alloc>
template<class Iter>
T* vector<T, Alloc>::_M_allocate_and_copy(size_type count, Iter first, Iter last)
{
    T* result = this->_M_end_of_storage.allocate(count);
    __uninitialized_copy<Iter, T*>(first, last, result, _IsPODType());
    return result;
}
template long* vector<long>::_M_allocate_and_copy<const long*>(size_type, const long*, const long*);
}
