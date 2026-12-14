//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00987670 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
