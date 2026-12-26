// NShape::CSubdivisionTriangle::~CSubdivisionTriangle() -- empty: the bases' inline destructors free the selected-point and point vectors at +0x14 / +0x08
// Leaf: ??1CSubdivisionTriangle@NShape@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00761BD0, 43 bytes. It stands directly behind the class's constructor 0x00761B90 (which stores the class table 0x0126A240),
//   as in Ego_r.pdb (tc_geometric_shapes.obj, constructor #34, this #35, then CTrack's constructor #36 = 0x00761F40). Both PDBs: ??1CSubdivisionTriangle@NShape@@UAE@XZ,
//   written. The two bases have the same bytes in copies of their own: ~CShape 0x00764F70, ~CClosedShapeBase 0x00765050.
// Callees: free @ 0x00BFEA14 twice.
// Shape: the stores of the tables 0x0126A240 and 0x0126A224 are dead and dropped; only the store of CShape's 0x0126A208 stays.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_NSHAPE_CONSTRUCTOR_BODIES_PASS26
#include "engine/NShape_CSubdivisionTriangle.h"
inline NShape::CShape::~CShape()
{
}
inline NShape::CClosedShapeBase::~CClosedShapeBase()
{
}
NShape::CSubdivisionTriangle::~CSubdivisionTriangle()
{
}
namespace {
NShape::CSubdivisionTriangle* CreateSubdivisionTriangle(CTCShapeManager& owner, const std::vector<C3DVector>& points)   // Fidelity: scaffolding, not retail; unused: a constructor call, so that the class table and its deleting destructor 0x00765370 are written here
{
    return new NShape::CSubdivisionTriangle(owner, points);
}
}
