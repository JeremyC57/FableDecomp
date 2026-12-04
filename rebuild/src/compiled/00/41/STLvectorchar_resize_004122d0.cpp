// Leaf: ?resize@?$vector@DV?$allocator@D@std@@@std@@QAEXIABD@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
namespace std {
template void vector<char>::resize(size_type,const value_type&);
}