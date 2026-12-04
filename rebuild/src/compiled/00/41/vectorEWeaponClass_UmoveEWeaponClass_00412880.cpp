// Leaf: ?resize@?$vector@DV?$allocator@D@std@@@std@@QAEXI@Z
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
namespace std {
template<> void vector<char>::resize(unsigned int, const char&);
template void vector<char>::resize(unsigned int);
}