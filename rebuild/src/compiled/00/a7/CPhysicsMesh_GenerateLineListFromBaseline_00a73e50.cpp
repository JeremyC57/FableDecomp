// 00a73e50 CPhysicsMesh::GenerateLineListFromBaseline
// Flags: /Gr
// Leaf: ?GenerateLineListFromBaseline@CPhysicsMesh@@ABEXMAAV?$CArray@VC2DLineF@@@@AAV?$CArray@J@@@Z
// Coordinator fix (pass 33 rows kit g13, route R-LNK2005-HEADER, 2026-12-14): a user that sees this body inline emits its out-of-line
//   copy as a pick-any COMDAT; this row defined it strongly, so Codex pass 33 row 0x00A74180 (which needs the body: declared only it
//   DIFFERs) gave LNK2005 in the real link. The body now lives in the shared engine/CPhysicsMeshGenerateLineListFromBaseline.h (0x00A74180's text, the same
//   statements as this row's), and this row emits the one pick-any COMDAT through an anonymous-namespace helper that names its own
//   leaf (GOTCHAS nf86 / nf88; EXTRA_RULES 2026-11-20 / 2026-12-08 B12A 1: a self-address helper is allowed).
//   Was: the same body as a strong out-of-line definition (47 lines).
#define FABLE_RETAIL_PHYSICS_MESH_BASELINE_PASS30
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPHYSICSMESH_INTERSECTION_PASS23
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_CPLANE_NORMAL_CTOR_PASS23
#define FABLE_RETAIL_C2DLINEF_FROM3D
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
// Inline-budget: the line array grows through the out-of-line copy at 00a13490.
#ifdef _MSC_VER
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#endif
#include "fable_assert.h"
#include "engine/C2DLineF.h"
#include "engine/CPlane.h"
#include "engine/CPhysicsMesh.h"
#include "engine/GFAngles.h"

#include "engine/CPhysicsMeshGenerateLineListFromBaseline.h"

namespace {
// Fidelity: scaffolding, not retail: names the shared header's inline (private) GenerateLineListFromBaseline in an explicit
// instantiation, where access is not checked (EXTRA_RULES 2026-11-20, the 0x00A1A170 form), so this object emits it out of line as a
// pick-any COMDAT (retail 0x00A73E50 is that copy). Internal to this TU; nothing calls it.
template <void (CPhysicsMesh::*Member)(float, CArray<C2DLineF>&, CArray<long>&) const>
class CGenerateLineListReference {
public:
    static void (CPhysicsMesh::*Reference())(float, CArray<C2DLineF>&, CArray<long>&) const { return Member; }
};
template class CGenerateLineListReference<&CPhysicsMesh::GenerateLineListFromBaseline>;
}