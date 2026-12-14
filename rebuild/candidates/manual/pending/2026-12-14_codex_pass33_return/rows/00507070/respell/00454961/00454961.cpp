// Leaf: ??$_M_allocate_and_copy@PBJ@?$vector@JV?$allocator@J@std@@@std@@IAEPAJIPBJ0@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#include "stlport/fable_containers.h"
namespace std {template<> long* __fastcall __uninitialized_copy<const long*,long*>(const long*,const long*,long*,const __true_type&);}
template long* std::vector<long>::_M_allocate_and_copy<const long*>(unsigned,const long*,const long*);
