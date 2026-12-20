// QuadricOptimiserInternals::COptimisedFace::COptimisedFace(const COptimisedFace&) -- the compiler-generated memberwise copy
//   constructor of the 72-byte optimised mesh face (index triples, edges, two tangents, flags)
// Leaf: ??0COptimisedFace@QuadricOptimiserInternals@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD0100, 131 bytes (`ret 4`, `this` returned in eax).
// Identity: FableWin.pdb name (one set = proven); binders __uninitialized_copy 0x00AD1990 and _M_insert_overflow 0x00AD4100 call it.
// Shape: engine/QuadricOptimiserTypes.h COptimisedFace (FABLE_RETAIL_QUADRIC_COPTIMISEDFACE, Ego_r.pdb layout); C3DVector has a user
//   copy constructor, so the implicit copy ctor is non-trivial and emitted memberwise out of line. A placement-new copy in this TU
//   makes VC7.1 emit it (as at HEAD).
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#include <new>
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"
// the use that makes the implicit copy constructor appear (its own symbol is graded)
QuadricOptimiserInternals::COptimisedFace* CopyFace(void* p, const QuadricOptimiserInternals::COptimisedFace& f) { return new (p) QuadricOptimiserInternals::COptimisedFace(f); }
