// Leaf: ??1?$vector@KV?$allocator@K@std@@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
// Inferred: the two Bandit quest vector cleanup sites call this specialization.
// See the paired caller comparison for the distinction between the two releases.
#include "stlport/fable_containers.h"

template std::vector<unsigned long>::~vector();
