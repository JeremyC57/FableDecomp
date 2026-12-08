// Behaviour test for 00762f50: rows/00762f50.cpp copied verbatim (shared headers), its out-of-line callees stubbed below so the calls
// and arguments are observable. CTCShapeManager::EditUpdateSplit()
// Pass: 00762f50_TEST PASS
#include <stdio.h>
#include <string.h>
// ---- source (verbatim) ----
// CTCShapeManager::EditUpdateSplit() -- editor: split the selected shape at its selected point; on success rebuild it from a copy of its points (same type) and re-add it in place of the old entry
// Leaf: ?EditUpdateSplit@CTCShapeManager@@QAEXXZ
// Retail: Fable.exe 0x00762F50, 108 bytes (plain `ret`); the twin of EditUpdateDelete 0x00762D80 without the else arm.
// Names: Ego_r.pdb 0x00774080 + FableWin.pdb 0x025D7C90 ?EditUpdateSplit@CTCShapeManager@@QAEXXZ (engine/CTCShapeManager.h
//   FABLE_RETAIL_CTCSHAPEMANAGER_EDITUPDATE, add-only); NShape::CShape::UpdateSplit 0x007622C0 (Ego_r 0x007732F0 + FableWin 0x025DCCE0,
//   engine/NShape_CClosedShapeBase.h FABLE_RETAIL_NSHAPE_CSHAPE_EDITUPDATES, add-only); CShape slot 1 = GetType; GetInstantiationFromEnum
//   0x007624E0 and AddNewShape 0x00762580 as in 0x00762D80.
// NFB11 (acctB_b12b11): ported off the row-local CPointVector / CShape / CShapePointer / CShapeVector models onto the shared headers
//   (the same port as EditUpdateDelete 0x00762D80), so every callee binds its own self.
// Callees: NShape::CShape::UpdateSplit 0x007622C0, vector<C3DVector>::vector(const vector&) 0x006F0810, NShape::CShape slot 1 (+0x04),
//   vector<CCountedPointer<NShape::CShape> >::erase(iterator) 0x00764D10, GetInstantiationFromEnum 0x007624E0, AddNewShape 0x00762580,
//   free 0x00BFEA14 (the copied vector's storage).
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

void CTCShapeManager::EditUpdateSplit()
{
    if (SelectedShape != PersistantShapes.end()) {
        NShape::CShape* shape = SelectedShape->Data;
        if (shape->UpdateSplit()) {
            std::vector<C3DVector> points(shape->Points);
            NShape::EShape type = shape->GetType();
            SelectedShape = PersistantShapes.erase(SelectedShape);
            AddNewShape(GetInstantiationFromEnum(type, points));
        }
    }
}
// ---- test ----
namespace NShape { enum EShape { SHAPE_CLOSED = 0, SHAPE_LINE = 1 }; }   // Ego_r.pdb TPI 0x299E2
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)
static bool g_survives = true;
static int g_deletePoint = 0, g_inst = 0, g_add = 0, g_erase = 0;
static NShape::EShape g_instType; static size_t g_instPoints = 0; static const C3DVector* g_instData = 0;
static NShape::CShape* g_added = 0; static NShape::CShape* g_newShape = 0;
namespace NShape {
CShape::~CShape() { }
void CShape::OnSerialise(CPersistContext&, long, const C2DCoordI&) { }
void CShape::UpdateSubdivisions() { }
bool CShape::UpdateSplit() { ++g_deletePoint; return g_survives; }
}
class CTestShape : public NShape::CShape {
public:
    NShape::EShape m_type;
    CTestShape(CTCShapeManager& owner, const std::vector<C3DVector>& points, NShape::EShape type) : CShape(owner, points), m_type(type) { }
    virtual NShape::EShape GetType() const { return m_type; }
    virtual void EditorDrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&, const CWorldMap&, const C3DVector&, const CRGBColour&) { }
    virtual bool IsPosInShape(const C3DVector&) const { return false; }
};
NShape::CShape::CShape(CTCShapeManager& owner, const std::vector<C3DVector>& pnts) : Owner(owner), Points(pnts) { }
namespace std {
template<class _Tp,class _Alloc> typename vector<_Tp,_Alloc>::iterator vector<_Tp,_Alloc>::erase(iterator position)
{
    ++g_erase;
    for (iterator i = position; i + 1 != this->_M_finish; ++i) { i->Data = (i + 1)->Data; i->Info = (i + 1)->Info; }
    --this->_M_finish;
    this->_M_finish->Data = 0; this->_M_finish->Info = 0;   // the test's pointers carry no count block
    return position;
}
}
CCountedPointer<NShape::CShape> CTCShapeManager::GetInstantiationFromEnum(NShape::EShape type, std::vector<C3DVector>& points)
{
    ++g_inst; g_instType = type; g_instPoints = points.size(); g_instData = points.empty() ? 0 : &points[0];
    CCountedPointer<NShape::CShape> r; r.Data = g_newShape; r.Info = 0;
    return r;
}
void CTCShapeManager::AddNewShape(CCountedPointer<NShape::CShape> shape) { ++g_add; g_added = shape.Data; shape.Data = 0; }
struct SManagerImage { void* vtable; void* parent; unsigned char flags[4]; CCountedPointer<NShape::CShape>* start; CCountedPointer<NShape::CShape>* finish;
                       CCountedPointer<NShape::CShape>* end_of_storage; CCountedPointer<NShape::CShape>* selected; unsigned char rest[0x14]; };
int main()
{
    SManagerImage img; memset(&img, 0, sizeof img);
    CTCShapeManager* m = (CTCShapeManager*)&img;
    std::vector<C3DVector> pts; pts.push_back(C3DVector(1.0f, 2.0f, 3.0f)); pts.push_back(C3DVector(4.0f, 5.0f, 6.0f));
    CTestShape a(*m, pts, NShape::SHAPE_CLOSED), b(*m, pts, NShape::SHAPE_LINE), fresh(*m, pts, NShape::SHAPE_LINE);
    CCountedPointer<NShape::CShape> slots[3];
    slots[0].Data = &a; slots[1].Data = &b;
    img.start = slots; img.finish = slots + 2; img.end_of_storage = slots + 3;
    img.selected = img.finish;                                     // nothing selected: no call
    m->EditUpdateSplit();
    CHECK(g_deletePoint == 0 && g_erase == 0 && g_inst == 0 && g_add == 0);
    img.selected = slots; g_survives = false;                      // the split fails: nothing changes
    m->EditUpdateSplit();
    CHECK(g_deletePoint == 1 && g_erase == 0 && g_inst == 0 && g_add == 0 && img.selected == slots && img.finish == slots + 2);
    g_newShape = &fresh; g_survives = true;                        // split: copy the points, erase, rebuild (same type), re-add
    m->EditUpdateSplit();
    CHECK(g_deletePoint == 2 && g_erase == 1 && g_inst == 1 && g_add == 1 && g_added == &fresh);
    CHECK(g_instType == NShape::SHAPE_CLOSED && g_instPoints == 2 && g_instData != 0 && g_instData != &a.Points[0] && g_instData->Y == 2.0f);
    CHECK(img.finish == slots + 1 && img.selected == slots && slots[0].Data == &b);
    if (fails) { printf("00762f50_TEST FAIL\n"); return 1; }
    printf("00762f50_TEST PASS\n");
    return 0;
}
