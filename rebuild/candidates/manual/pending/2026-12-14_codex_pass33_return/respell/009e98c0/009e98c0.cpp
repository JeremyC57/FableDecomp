// Leaf: ??4?$back_insert_iterator@V?$vector@EV?$allocator@E@std@@@std@@@std@@QAEAAV01@ABE@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"

namespace std {
typedef back_insert_iterator<vector<unsigned char> > ByteInserter;
template ByteInserter& ByteInserter::operator=(const unsigned char&);
}
