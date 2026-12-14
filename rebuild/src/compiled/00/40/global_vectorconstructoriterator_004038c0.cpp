// `vector constructor iterator'(void* arr, int size, int count, ctor) -- default-construct `count` elements of `size` bytes in place
// Retail: Fable.exe (TLC, VC7.1) @ 0x004038C0, 48 bytes. Callees: `ctor` (indirect, __fastcall).
//
// The runtime helper the compiler emits for `new T[n]` and for arrays of class-type members: it walks
// the storage element by element, calling the class constructor on each. Nothing in the game calls it
// directly; constructors of objects that contain arrays of non-trivial members do. A zero count is a
// no-op.
//
// Matching: the loop is written as `count-1 >= 0` then a do/while on `m+1` so the compiler emits the
// `dec; js` guard followed by a counted loop rather than a top-tested `for`.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Construct each element, stepping by the element size.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004038c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
