// Leaf: ?erase@?$vector@_NV?$allocator@_N@std@@@std@@QAEPA_NPA_N0@Z
// Retail 004676BB. The inline STLport range erase moves the surviving bytes,
// updates the finish pointer and returns the first iterator of the erased range.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
#include "stlport/fable_containers.h"

template bool* std::vector<bool>::erase(bool*, bool*);
