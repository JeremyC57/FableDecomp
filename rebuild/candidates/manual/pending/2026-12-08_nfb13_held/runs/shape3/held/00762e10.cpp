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
#define FABLE_RETAIL_NSHAPE_CSHAPE_GETPOINTSLIST
#define FABLE_RETAIL_STLP_VECTOR_C
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CTCShapeManager.h"
#include "engine/NShape_CClosedShapeBase.h"

bool NShape::CShape::UpdateDisplacePoints(const C3DVector& delta)
{
    bool moved = false;
    for (std::vector<std::vector<C3DVector>::iterator>::iterator it = SelectedPoints.begin(); it != SelectedPoints.end(); ++it) {
        moved = true;
        **it += delta;
    }
    return moved;
}

void CTCShapeManager::EditUpdateDisplacement(const C3DVector& displacement)
{
    C3DVector delta(displacement.X, displacement.Y, 0.0f);
    if (SelectedShape != PersistantShapes.end()) {
        NShape::CShape* shape = SelectedShape->Data;
        std::vector<C3DVector> points;
        if (shape->UpdateDisplacePoints(delta)) {
            points = shape->GetPointsList();
        } else {
            points = shape->GetPointsList();
            for (std::vector<C3DVector>::iterator p = points.begin(); p != points.end(); ++p)
                *p += delta;
        }
        NShape::EShape type = shape->GetType();
        SelectedShape = PersistantShapes.erase(SelectedShape);
        AddNewShape(GetInstantiationFromEnum(type, points));
    }
}
