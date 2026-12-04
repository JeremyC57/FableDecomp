// Leaf: ?resize@?$vector@GV?$allocator@G@std@@@std@@QAEXIABG@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
namespace std {
template void vector<unsigned short>::resize(size_type,const value_type&);
}