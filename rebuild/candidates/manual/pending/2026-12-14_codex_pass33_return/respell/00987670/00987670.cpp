// Leaf: ??0C4DVector@@QAE@XZ
// Flags: /O2 /Oy /W3
#include "engine/C4DVector.h"
#include <new>

// Fidelity: scaffolding, not retail. Instantiate placement construction
// for an actual array element type, so VC7.1 supplies its own helper.
template<class T>
inline T* ConstructArray(void* storage, unsigned count)
{
    return ::new (storage) T[count];
}
template C4DVector* ConstructArray<C4DVector>(void*, unsigned);
