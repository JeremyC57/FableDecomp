// NShape::CBasicShape::~CBasicShape() -- empty: Subdivisions at +0x20 is destroyed (its counted pointers, then the block), then the base's two vectors are freed
// Leaf: ??1CBasicShape@NShape@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00762480, 83 bytes. Both PDBs: ??1CBasicShape@NShape@@UAE@XZ (Ego_r.pdb tc_geometric_shapes.obj #44, behind the constructor).
// Callees: the range destroy std::__destroy_aux<CCountedPointer<NShape::CSubdivisionTriangle>*> @ 0x00764EE0, free @ 0x00BFEA14 three times.
// Class tables: 0x0126A31C NShape::CBasicShape, then 0x0126A208 NShape::CShape; CClosedShapeBase's store between them is dead.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/NShape_CBasicShape.h"
namespace std {
template<> void FABLE_FASTCALL __destroy_aux(CCountedPointer<NShape::CSubdivisionTriangle>* first, CCountedPointer<NShape::CSubdivisionTriangle>* last, const __false_type&);   // 0x00764EE0
}
inline NShape::CShape::~CShape()
{
}
inline NShape::CClosedShapeBase::~CClosedShapeBase()
{
}
NShape::CBasicShape::~CBasicShape()
{
}
