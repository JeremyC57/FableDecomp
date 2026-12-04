// Leaf: ?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z
// Flags: /Gr
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"

#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif

namespace std {
template<> void FABLE_FASTCALL _Destroy<CCharString*>(CCharString*, CCharString*);

template<class T,class A> T* vector<T,A>::erase(T* first, T* last)
{
    T* source = last;
    T* result = first;
    for (ptrdiff_t count = this->_M_finish - source; count > 0; --count) {
        *result = *source;
        ++source;
        ++result;
    }
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}

template CCharString* vector<CCharString>::erase(CCharString*,CCharString*);
}
