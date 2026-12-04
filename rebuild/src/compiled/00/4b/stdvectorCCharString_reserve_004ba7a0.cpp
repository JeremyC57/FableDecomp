// Leaf: ?reserve@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXI@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"

namespace std {
template<class T,class A> void vector<T,A>::reserve(size_type n)
{
    if (this->capacity() < n) {
        size_type old_size=this->size();
        T* ptr;
        if (this->_M_start) {
            ptr=this->_M_allocate_and_copy(n,this->_M_start,this->_M_finish);
            this->_M_clear();
        } else {
            ptr=this->_M_end_of_storage.allocate(n);
        }
        this->_M_set(ptr,ptr+old_size,ptr+n);
    }
}
template void vector<CCharString>::reserve(size_type);
}
