// NShape::CShape::StatOnSerialise(CTCShapeManager& owner, CPersistContext& context, long shape_number, const C2DCoordI& offset, C2DBoxF& bounds) -- load saved shape `shape_number` ("Shape[<n>]": its type name, point count and points, each point's X/Y offset by the map position), build a CBasicShape (closed; widens the closed-shape bounds) or a CTrack (line) and hand it to the manager; an unknown type is dropped
// Leaf: ?StatOnSerialise@CShape@NShape@@SIXAAVCTCShapeManager@@AAVCPersistContext@@JABVC2DCoordI@@AAVC2DBoxF@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) 0x00762620, 1160 bytes, public static __fastcall `ret 0Ch`; Ego_r.pdb 0x007736A0 + FableWin.pdb 0x025D9B20
//   (tc_geometric_shapes TU: Ego_r order CTrack ctor 0x00772F80, CBasicShape ctor 0x00773480, AddNewShape 0x00773620, this 0x007736A0).
// Callees: CCharString(const char*, long) 0x0099EBF0, GFIntToCharString 0x0099F830, operator+(const CCharString&, const CCharString&) 0x0099F570,
//   operator+(const CCharString&, const char*) 0x0099F600, ~CCharString 0x0099EAE0, CCharString() 0x0099E4B0, operator const char* 0x0099E4C0,
//   CPersistContext::Transfer<CCharString / long / float> 0x004109A0 / 0x00410BE0 / 0x00410620, vector<C3DVector>::_M_insert_overflow 0x0066E370,
//   CBasicString<char>::Compare 0x00411570, operator new 0x00BFEA1A, vector<C3DVector> copy 0x006F0810, CCountedPointer<NShape::CShape>::Reset
//   0x007642C0, NShape::CShape::GetBounds 0x00760BC0, NShape::CTrack::CTrack 0x00761F40, CTCShapeManager::AddNewShape 0x00762580, operator delete
//   0x00BFE9BC, free 0x00BFEA14. Data: the TU's anonymous-namespace CCharStrings CLOSED_STRING_NAME 0x013BAD8C, LINE_STRING_NAME 0x013BAD90 and
//   LEGACY_SHAPE_TYPE 0x013BAD94 (Ego_r.pdb `dynamic initializer for 'LEGACY_SHAPE_TYPE'`; copy-initialised from CLOSED_STRING_NAME).
// Shape: FableWin's statement order (shape_def, type + its keyed Transfer with LEGACY_SHAPE_TYPE as the default, points, the two-argument
//   size Transfer, the point loop, pshape, the two type compares; the debug-only error report on the unknown type is compiled out). Retail's
//   TU holds every callee body, so VC7.1 knows none of them captures `points`, `pshape`, `type` or the zero default temporaries: the three
//   float defaults are stored once before the loop, points._M_finish lives in edi, type's string data stays in esi across Compare, and pshape
//   is released with `dec [esi] ; jne`. Each body is visible here and still called: Reset (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE), the
//   named Transfer template (FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY), Compare (FABLE_RETAIL_CBASICSTRING_COMPARE_BODY), the vector copy and
//   growth (FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE / _OVERFLOW_OUTOFLINE) and the CTrack constructor below. Measured (b1208 run 11): all opaque
//   1269 bytes; + Reset 1194; + Transfer bodies 1173; + CTrack ctor 1166; + Compare 1160 = RELOCATION_MATCH; the CTrack ctor declaration-only
//   with everything else in place DIFFER(1167v1160).
// Same-TU body (R3, for the coordinator): NShape::CTrack::CTrack is the landed 0x00761F40 body (text of NShapeCTrack_CTrack_00761f40.cpp),
//   defined here as retail's TU defines it before this function; its copy in this object is EQ with retail 0x00761F40 (208 bytes). It is a
//   strong duplicate definition of a landed row (LNK2005 in object mode); the declaration-only control changes the leaf (above).
// Loop form: FableWin 0x025D9E3E shows the VC6 for-scope `xor edx,edx ; je ; jmp` before the point loop, spelled `if(false){} else for`.
// Inline: ~CShape and ~CClosedShapeBase have no out-of-line ??1 in Ego_r.pdb (FableWin only); the row carries their empty inline bodies as
//   the landed 0x00761F40 does for ~CShape, so the vftables' pick-any ??_GCShape / ??_GCClosedShapeBase equal retail 0x00764FC0 / 0x00765080.
// Pick-any: FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE + FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 + FABLE_RETAIL_C3DVECTOR(_ORIGINAL_COPY_FORMAL)
//   are scaffolding for the vector<C3DVector>::_M_insert_overflow copy only (the same-TU 0x007634E0 configuration: expanded fill and head copy,
//   fastcall tail copy 0x0066DDF0); without them the leaf is unchanged (p14 RELOCATION_MATCH) but the copy is 254 bytes, NEQ retail 0x0066E370.
//   Every emitted copy with a retail address is EQ under both checkers (22 table-bound + 6 by hand).
// Headers (overlay hdr/, hdr/README.md): FABLE_RETAIL_NSHAPE_CSHAPE_GETBOUNDS, FABLE_RETAIL_NSHAPE_CBASICSHAPE_CTOR_BODY, FABLE_RETAIL_CTCSHAPEMANAGER_ADDNEWSHAPE.
// Unit (C_SHAPES_1): this file is retail's tc_geometric_shapes object as far as it is landed: 0x00761200, 0x00761F40, 0x00762440, 0x007624E0,
//   this function, 0x00762AB0 and 0x00762E10 in the order of their addresses. 0x00762E10 needs the bodies of both constructors in its file:
//   with declarations only it has 305 bytes, not 311.
// Names: CTrack modelled row-locally as the landed 0x00761F40 / 0x007650D0 rows do (no engine header). NAME_FIXES.tsv: AddNewShape 0x00762580
//   and LEGACY_SHAPE_TYPE 0x013BAD94 landed spellings.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHAPEMANAGER
#define FABLE_RETAIL_CTCSHAPEMANAGER_ADDNEWSHAPE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_NSHAPE_CONSTRUCTOR_BODIES_PASS26
#define FABLE_RETAIL_NSHAPE_CSHAPE_STATONSERIALISE
#define FABLE_RETAIL_NSHAPE_CSHAPE_GETBOUNDS
#define FABLE_RETAIL_NSHAPE_CSHAPE_GETPOINTSLIST
#define FABLE_RETAIL_NSHAPE_CSHAPE_GETPOINTS
#define FABLE_RETAIL_CTCSHAPEMANAGER_DRAWSHAPES
#define FABLE_RETAIL_CTCSHAPEMANAGER_EDITUPDATE
#define FABLE_RETAIL_CTCSHAPEMANAGER_GETINSTANTIATIONFROMENUM
#define FABLE_RETAIL_NSHAPE_CSHAPE_EDITUPDATES
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22   // _M_allocate_and_copy is protected, as its home 0x0075B800 has it
#include <math.h>
#pragma intrinsic(sqrt)
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DCoordI.h"
#include "engine/C2DBoxF.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/CTCShapeManager.h"
#include "engine/NShape_CClosedShapeBase.h"
#include "engine/NShape_CBasicShape.h"
CCharString FABLE_FASTCALL GFIntToCharString(long value);                   // 0x0099F830
namespace {
extern CCharString CLOSED_STRING_NAME;                                      // 0x013BAD8C
extern CCharString LINE_STRING_NAME;                                        // 0x013BAD90
extern CCharString LEGACY_SHAPE_TYPE;                                       // 0x013BAD94
}
inline NShape::CShape::~CShape()
{
}
inline NShape::CClosedShapeBase::~CClosedShapeBase()
{
}
namespace NShape {
enum EShape { SHAPE_BASIC = 0, SHAPE_TRACK = 1 };   // enumerator names descriptive (values from the switch)
class CTrack : public CShape {                                              // vtable 0x0126A288, 0x28 bytes
public:
    CTrack(CTCShapeManager& owner, const std::vector<C3DVector>& points);  // 0x00761F40
    virtual ~CTrack() { }
    virtual EShape GetType() const;                                                     // 0x007650C0
    virtual void EditorDrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&, const CWorldMap&, const C3DVector&, const CRGBColour&);   // 0x00761620
    virtual bool IsPosInShape(const C3DVector&) const;                                  // 0x00761740
    long  TrackTraverser;                                                               // +0x20
    float TrackLength;                                                                  // +0x24
};
}
// 0x00761200
bool NShape::CShape::UpdateDisplacePoints(const C3DVector& delta)
{
    bool moved = false;
    for (std::vector<C3DVector*>::iterator it = SelectedPoints.begin(); it != SelectedPoints.end(); ++it) {
        moved = true;
        **it += delta;
    }
    return moved;
}
// Same-TU body: retail 0x00761F40 (see the header note).
NShape::CTrack::CTrack(CTCShapeManager& owner, const std::vector<C3DVector>& points)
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
// 0x00762440
NShape::CBasicShape::CBasicShape(CTCShapeManager& owner, const std::vector<C3DVector>& pnts)
    : CClosedShapeBase(owner, pnts)
{
}
// 0x007624E0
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
// 0x00762620
void FABLE_FASTCALL NShape::CShape::StatOnSerialise(CTCShapeManager& owner, CPersistContext& context, long shape_number, const C2DCoordI& offset, C2DBoxF& bounds)
{
    CCharString shape_def = CCharString("Shape[") + GFIntToCharString(shape_number) + CCharString("]");
    CCharString type;
    context.Transfer(shape_def + CCharString(".Type"), type, LEGACY_SHAPE_TYPE);
    std::vector<C3DVector> points;
    long size_guy;
    context.Transfer(shape_def + CCharString(".size()"), size_guy);
    if(false){} else for (long c1 = 0; c1 != size_guy; ++c1) {
        C3DVector pos;
        float reader;
        CCharString searcher = shape_def + CCharString(".pos[") + GFIntToCharString(c1) + CCharString("]");
        context.Transfer(searcher + ".X", reader);
        pos.X = offset.X + reader;
        context.Transfer(searcher + ".Y", reader);
        pos.Y = offset.Y + reader;
        context.Transfer(searcher + ".Z", reader);
        pos.Z = reader;
        points.push_back(pos);
    }
    CCountedPointer<CShape> pshape;
    if (type == CLOSED_STRING_NAME) {
        pshape.Reset(new CBasicShape(owner, points));
        C2DBoxF this_bounds;
        pshape->GetBounds(this_bounds);
        if (this_bounds.TLX < bounds.TLX) bounds.TLX = this_bounds.TLX;
        if (this_bounds.TLY < bounds.TLY) bounds.TLY = this_bounds.TLY;
        if (this_bounds.BRX > bounds.BRX) bounds.BRX = this_bounds.BRX;
        if (this_bounds.BRY > bounds.BRY) bounds.BRY = this_bounds.BRY;
    } else if (type == LINE_STRING_NAME) {
        pshape.Reset(new CTrack(owner, points));
    } else {
        return;
    }
    owner.AddNewShape(pshape);
}
// 0x00762AB0
void CTCShapeManager::InitialiseFrom(CTCShapeManager& other)
{
    for (std::vector<CCountedPointer<NShape::CShape> >::iterator it = other.PersistantShapes.begin(); it != other.PersistantShapes.end(); ++it) {
        std::vector<C3DVector> points = (*it)->GetPointsList();
        AddNewShape(CCountedPointer<NShape::CShape>(new NShape::CBasicShape(*this, points)));
    }
}
// 0x00762E10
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
