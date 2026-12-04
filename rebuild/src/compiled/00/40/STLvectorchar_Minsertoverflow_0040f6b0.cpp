// Leaf: ?_M_insert_overflow@?$vector@DV?$allocator@D@std@@@std@@IAEXPADABDABU__true_type@2@I_N@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_CHAR
#include "stlport/fable_containers.h"
namespace std {
template void vector<char>::_M_insert_overflow(char*, const char&, const __true_type&, unsigned int, bool);
}