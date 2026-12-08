// QuadricOptimiserInternals::COptimisedVertex::operator=(const COptimisedVertex&) -- the compiler-generated member-wise assignment of an optimiser vertex (positions, quadric, cost, face set, flags, group and pair-contraction maps)
// Leaf: ??4COptimisedVertex@QuadricOptimiserInternals@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD7050, 196 bytes (`ret 4`, returns `this`). Ego_r + FableWin (0002:30806320, 260 bytes) name it.
// NFB11 run tree6140 (D-NFB10-3): moved off the local std / COptimisedVertex model onto engine/QuadricOptimiserTypes.h + stlport/fable_map.h.
//   STLport 4.6's set / map assignments are the implicit `_M_t = x._M_t`, so the three calls are the trees' operator= by their selves:
//   0x00AD3720 set<unsigned long> tree, 0x00AD3E30 map<unsigned long,float> tree, 0x00AD6140 map<unsigned long,CContractionReference>
//   tree (was bound as the local map / set spellings with U?$allocator). Shape: the C3DVector assignments, a 22-dword `rep movsd` for the
//   quadric, then the three tree calls; nothing user-written, one assignment in the TU makes VC emit it.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#include <new>
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {
// Emission helper: COptimisedVertex::operator= is implicit (Ego_r / FableWin compiler-generated); one assignment makes VC7.1 emit it.
void AssignVertex(COptimisedVertex& to, const COptimisedVertex& from) { to = from; }
}
