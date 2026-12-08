// CTCShapeManager::AddNewShape(CCountedPointer<NShape::CShape> shape) -- let the shape rebuild its subdivisions (slot 5), then insert a line shape at the front of PersistantShapes (selecting the first) or append any other shape (selecting the last); the by-value pointer is released on exit
// Leaf: ?AddNewShape@CTCShapeManager@@QAEXV?$CCountedPointer@VCShape@NShape@@@@@Z
// Retail: Fable.exe 0x00762580, 148 bytes (`ret 8`: one by-value 8-byte counted pointer).
// Names: Ego_r.pdb 0x00773620 + FableWin.pdb 0x025D7FD0 ?AddNewShape@CTCShapeManager@@QAEXV?$CCountedPointer@VCShape@NShape@@@@@Z
//   (engine/CTCShapeManager.h FABLE_RETAIL_CTCSHAPEMANAGER_ADDNEWSHAPE, B's b1208 opt-in). NShape::CShape slot 1 = GetType, slot 5 =
//   UpdateSubdivisions (engine/NShape_CClosedShapeBase.h); EShape SHAPE_CLOSED = 0 / SHAPE_LINE = 1 (Ego_r.pdb TPI 0x299E2 / 0x299E3
//   `NShape::EShape`; CTrack::GetType 0x007650C0 returns 1). PersistantShapes / SelectedShape: Ego_r.pdb members, typed by
//   FABLE_RETAIL_CTCSHAPEMANAGER_DRAWSHAPES.
// NFB11 (acctB_b12b11): ported off the row-local CShape / CShapeVector / CShapePointer models onto the shared headers, so the callees
//   bind their own selves: STLport vector<CCountedPointer<NShape::CShape> >::insert 0x007658B0 and _M_insert_overflow 0x007656D0,
//   push_back expanded.
// Shape: retail's TU (tc_geometric_shapes) holds both bodies, so VC7.1 knows neither call keeps the argument's address: the two
//   counted-pointer words stay in esi / ebx across the shape's virtual calls and the push_back copy. Both bodies are visible here and
//   still called: FABLE_RETAIL_STLP_VECTOR_INSERT_NOINLINE (new add-only opt-in, stlport/fable_containers.h) and
//   FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE. Measured: both declaration-only 69 instructions (reloads after each virtual call,
//   a 4-byte frame slot for the tag); overflow visible + insert declaration-only 67; both visible = retail's 62.
// Pick-any (the COMDATs the visible bodies emit, each EQ at its retail address under pk_all): the fastcall noinline STLport helpers
//   retail's overflow / insert call -- FABLE_STLP_OUTOFLINE_UNINIT_COPY (0x00763E70), FABLE_STLP_OUTOFLINE_UNINIT_FILL_N (0x00763EB0),
//   FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL (0x00764C40), FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD +
//   _COPY_BACKWARD_NOINLINE (0x00764640); with them _M_insert_overflow (0x007656D0), insert (0x007658B0), operator= (0x00764400) and
//   ShareData (0x00763D30) are EQ too. Without them the leaf is unchanged but the overflow / insert copies are NEQ.
// Callees: NShape::CShape slots 5 / 1, vector::insert 0x007658B0, vector::_M_insert_overflow 0x007656D0, the count block's
//   `__fastcall` DeleteFunc, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHAPEMANAGER
#define FABLE_RETAIL_CTCSHAPEMANAGER_ADDNEWSHAPE
#define FABLE_RETAIL_CTCSHAPEMANAGER_DRAWSHAPES
#define FABLE_RETAIL_STLP_VECTOR_INSERT_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CTCShapeManager.h"
#include "engine/NShape_CClosedShapeBase.h"

namespace NShape {
enum EShape { SHAPE_CLOSED = 0, SHAPE_LINE = 1 };   // Ego_r.pdb TPI 0x299E2
}

void CTCShapeManager::AddNewShape(CCountedPointer<NShape::CShape> shape)
{
    shape->UpdateSubdivisions();
    if (shape->GetType() == NShape::SHAPE_LINE) {
        PersistantShapes.insert(PersistantShapes.begin(), shape);
        SelectedShape = PersistantShapes.begin();
    } else {
        PersistantShapes.push_back(shape);
        SelectedShape = PersistantShapes.end() - 1;
    }
}
