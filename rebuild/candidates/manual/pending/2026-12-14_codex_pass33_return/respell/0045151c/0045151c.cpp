// Leaf: ??1?$_Vector_base@KV?$allocator@K@std@@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
// Inferred: the two Bandit quest vector cleanup sites call this specialization.
// See the paired caller comparison for the distinction between the two releases.
#include "stlport/fable_containers.h"

template std::_Vector_base<unsigned long,std::allocator<unsigned long> >::~_Vector_base();
