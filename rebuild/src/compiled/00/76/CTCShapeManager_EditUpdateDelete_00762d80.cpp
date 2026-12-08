// CTCShapeManager::EditUpdateDelete() -- editor: delete the selected point of the selected shape; when the shape survives, rebuild it from a copy of its points (same type) and re-add it, otherwise drop it from PersistantShapes
// Leaf: ?EditUpdateDelete@CTCShapeManager@@QAEXXZ
// Retail: Fable.exe 0x00762D80, 135 bytes (plain `ret`).
// Names: Ego_r.pdb 0x00773E00 + FableWin.pdb 0x025D7680 ?EditUpdateDelete@CTCShapeManager@@QAEXXZ (engine/CTCShapeManager.h
//   FABLE_RETAIL_CTCSHAPEMANAGER_EDITUPDATE, add-only); NShape::CShape::UpdateDeletePoint 0x00762010 (Ego_r 0x00773090 + FableWin
//   0x025DC900, engine/NShape_CClosedShapeBase.h FABLE_RETAIL_NSHAPE_CSHAPE_EDITUPDATES, add-only); CShape slot 1 = GetType;
//   CTCShapeManager::GetInstantiationFromEnum 0x007624E0 (Ego_r 0x00773560 + FableWin, FABLE_RETAIL_CTCSHAPEMANAGER_GETINSTANTIATIONFROMENUM);
//   CTCShapeManager::AddNewShape 0x00762580 (Ego_r 0x00773620 + FableWin 0x025D7FD0).
// NFB11 (acctB_b12b11): ported off the row-local CPointVector / CShape / CShapePointer / CShapeVector models onto the shared headers,
//   so every callee binds its own self: vector<C3DVector> copy 0x006F0810, vector<CCountedPointer<NShape::CShape> >::erase 0x00764D10,
//   GetInstantiationFromEnum 0x007624E0 (was the stand-in CreateShape(long, const CPointVector&)), AddNewShape 0x00762580 (was the
//   UCShapePointer spelling).
// Callees: NShape::CShape::UpdateDeletePoint 0x00762010, vector<C3DVector>::vector(const vector&) 0x006F0810, NShape::CShape slot 1
//   (+0x04), vector<CCountedPointer<NShape::CShape> >::erase(iterator) 0x00764D10, GetInstantiationFromEnum 0x007624E0, AddNewShape
//   0x00762580, free 0x00BFEA14 (the copied vector's storage).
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

void CTCShapeManager::EditUpdateDelete()
{
    if (SelectedShape != PersistantShapes.end()) {
        NShape::CShape* shape = SelectedShape->Data;
        if (shape->UpdateDeletePoint()) {
            std::vector<C3DVector> points(shape->Points);
            NShape::EShape type = shape->GetType();
            SelectedShape = PersistantShapes.erase(SelectedShape);
            AddNewShape(GetInstantiationFromEnum(type, points));
        } else
            SelectedShape = PersistantShapes.erase(SelectedShape);
    }
}
