// Leaf: ?GetInstantiationFromEnum@CTCShapeManager@@QAE?AV?$CCountedPointer@VCShape@NShape@@@@W4EShape@NShape@@AAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z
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
#define FABLE_RETAIL_NSHAPE_CSHAPE_GETPOINTS
#define FABLE_RETAIL_STLP_VECTOR_COPY_NOINLINE
#define FABLE_RETAIL_NSHAPE_CONSTRUCTOR_BODIES_PASS26
#define FABLE_RETAIL_NSHAPE_CBASICSHAPE_CTOR_BODY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22   // _M_allocate_and_copy is protected, as its home 0x0075B800 has it
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CTCShapeManager.h"
#include "engine/NShape_CClosedShapeBase.h"
#include "engine/NShape_CBasicShape.h"
#include <math.h>
#pragma intrinsic(sqrt)

namespace NShape {
enum EShape { SHAPE_BASIC = 0, SHAPE_TRACK = 1 };   // enumerator names descriptive (values from the switch)


// The two base destructors are visible inline bodies in retail: the deleting destructors 0x00764FC0 and 0x00765080 have them expanded.
inline CShape::~CShape() { }                       // 0x00764F70
inline CClosedShapeBase::~CClosedShapeBase() { }

class CTrack : public CShape {                     // 0x28 bytes
public:
    CTrack(CTCShapeManager& owner, const std::vector<C3DVector>& points);        // 0x00761F40
    virtual ~CTrack() { }
    virtual EShape GetType() const;
    virtual void EditorDrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&, const CWorldMap&, const C3DVector&, const CRGBColour&);
    virtual bool IsPosInShape(const C3DVector& pos) const;
    long  TrackTraverser;                              // +0x20
    float TrackLength;                                 // +0x24
};
CTrack::CTrack(CTCShapeManager& owner, const std::vector<C3DVector>& points)
    : CShape(owner, points), TrackTraverser(0), TrackLength(0)
{
    if (Points.size() > 1) {
        const C3DVector* it = Points.begin();
        C3DVector previous = *it;
        ++it;
        while (it != Points.end()) {
            const C3DVector& point = *it++;
            float dx = point.X - previous.X;
            float dy = point.Y - previous.Y;
            float dz = point.Z - previous.Z;
            TrackLength += (float)sqrt(dx * dx + dy * dy + dz * dz);
            previous = point;
        }
    }
}
} // namespace NShape

namespace NShape {
bool CShape::UpdateDisplacePoints(const C3DVector& delta)
{
    bool moved = false;
    for (std::vector<C3DVector*>::iterator it = SelectedPoints.begin(); it != SelectedPoints.end(); ++it) {
        moved = true;
        **it += delta;
    }
    return moved;
}
}
CCountedPointer<NShape::CShape> CTCShapeManager::GetInstantiationFromEnum(NShape::EShape type, std::vector<C3DVector>& points)
{
    CCountedPointer<NShape::CShape> shape;
    switch (type) {
    case NShape::SHAPE_BASIC:
        shape.Reset(new NShape::CBasicShape(*this, points));
        break;
    case NShape::SHAPE_TRACK:
        shape.Reset(new NShape::CTrack(*this, points));
        break;
    }
    return shape;
}

void CTCShapeManager::EditUpdateDisplacement(const C3DVector& displacement)
{
    C3DVector delta(displacement.X, displacement.Y, 0.0f);
    if (SelectedShape != PersistantShapes.end()) {
        NShape::CShape* shape = SelectedShape->Data;
        std::vector<C3DVector> points;
        if (shape->UpdateDisplacePoints(delta)) {
            points = shape->GetPoints();
        } else {
            points = shape->GetPoints();
            for (std::vector<C3DVector>::iterator p = points.begin(); p != points.end(); ++p)
                *p += delta;
        }
        NShape::EShape type = shape->GetType();
        SelectedShape = PersistantShapes.erase(SelectedShape);
        AddNewShape(GetInstantiationFromEnum(type, points));
    }
}
