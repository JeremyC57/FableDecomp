// Leaf: ??$_M_allocate_and_copy@PBVCCharString@@@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEPAVCCharString@@IPBV2@0@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"

#pragma optimize("s",on)
namespace std {
template<> template<> CCharString* vector<CCharString>::_M_allocate_and_copy<const CCharString*>(size_type n,const CCharString* first,const CCharString* last)
{
    CCharString* dest=this->_M_end_of_storage.allocate(n);
    const CCharString* source=first;
    CCharString* out=dest;
    for(;source!=last;++source,++out) new(out) CCharString(*source);
    return dest;
}
}
