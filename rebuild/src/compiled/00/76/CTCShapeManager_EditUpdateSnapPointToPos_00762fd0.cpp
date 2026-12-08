// CTCShapeManager::EditUpdateSnapPointToPos(const C3DVector& pos) -- editor: with exactly one selected point, move it to `pos`, then rebuild the shape from a copy of its points (same type) and re-add
// Leaf: ?EditUpdateSnapPointToPos@CTCShapeManager@@QAEXABVC3DVector@@@Z
// Retail: Fable.exe 0x00762FD0, 141 bytes (`ret 4`); same rebuild tail as EditUpdateDelete 0x00762D80.
// Names: Ego_r.pdb 0x00774130 + FableWin.pdb 0x025D7E30 ?EditUpdateSnapPointToPos@CTCShapeManager@@QAEXABVC3DVector@@@Z
//   (engine/CTCShapeManager.h FABLE_RETAIL_CTCSHAPEMANAGER_EDITUPDATE, add-only); NShape::CShape::SelectedPoints (Ego_r member, +0x14);
//   CShape slot 1 = GetType; GetInstantiationFromEnum 0x007624E0 and AddNewShape 0x00762580 as in 0x00762D80.
// NFB11 (acctB_b12b11): ported off the row-local CPointVector / CShape / CShapePointer / CShapeVector models onto the shared headers
//   (the same port as EditUpdateDelete 0x00762D80), so every callee binds its own self.
// Callees: vector<C3DVector>::vector(const vector&) 0x006F0810, NShape::CShape slot 1 (+0x04), vector<CCountedPointer<NShape::CShape> >::
//   erase(iterator) 0x00764D10, GetInstantiationFromEnum 0x007624E0, AddNewShape 0x00762580, free 0x00BFEA14.
// `size() == 1` compiles to `(finish - start) & ~3 == 4`; the point is the implicit 12-byte assignment (the expanded body of
//   Ego_r.pdb's NShape::CShape::UpdateSnapPointToPos, no out-of-line copy in retail).
// Shape: GetInstantiationFromEnum's by-value result is built straight in AddNewShape's argument area (`sub esp,8 ; mov ecx,esp`);
//   the erase result's store into SelectedShape is scheduled after the pushes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHAPEMANAGER
#define FABLE_RETAIL_CTCSHAPEMANAGER_ADDNEWSHAPE
#define FABLE_RETAIL_CTCSHAPEMANAGER_DRAWSHAPES
#define FABLE_RETAIL_CTCSHAPEMANAGER_GETINSTANTIATIONFROMENUM
#define FABLE_RETAIL_CTCSHAPEMANAGER_EDITUPDATE
#define FABLE_RETAIL_NSHAPE_CSHAPE_EDITUPDATES
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CTCShapeManager.h"
#include "engine/NShape_CClosedShapeBase.h"

void CTCShapeManager::EditUpdateSnapPointToPos(const C3DVector& pos)
{
    if (SelectedShape != PersistantShapes.end()) {
        NShape::CShape* shape = SelectedShape->Data;
        if (shape->SelectedPoints.size() == 1) {
            *shape->SelectedPoints[0] = pos;
            std::vector<C3DVector> points(shape->Points);
            NShape::EShape type = shape->GetType();
            SelectedShape = PersistantShapes.erase(SelectedShape);
            AddNewShape(GetInstantiationFromEnum(type, points));
        }
    }
}
