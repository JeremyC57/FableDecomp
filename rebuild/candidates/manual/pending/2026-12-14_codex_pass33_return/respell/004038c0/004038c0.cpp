// Leaf: ??_H@YGXPAXIHP6EPAX0@Z@Z
// Flags: /O2 /Oy /W3 /Ob0
#define FABLE_RETAIL_OPINION_TRAITS_CTOR
#include "engine/COpinionPersonalityDef.h"
#include <new>

// Fidelity: scaffolding, not retail. Instantiate placement construction
// for an actual array element type, so VC7.1 supplies its own helper.
template<class T>
inline T* ConstructArray(void* storage, unsigned count)
{
    return ::new (storage) T[count];
}
template COpinionPersonalityTraits* ConstructArray<COpinionPersonalityTraits>(void*, unsigned);
