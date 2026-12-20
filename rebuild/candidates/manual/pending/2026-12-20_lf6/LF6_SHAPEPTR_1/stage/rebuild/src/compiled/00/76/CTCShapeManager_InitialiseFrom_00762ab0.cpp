// Leaf: ?InitialiseFrom@CTCShapeManager@@QAEXPBV1@@Z
// CTCShapeManager::InitialiseFrom(const CTCShapeManager* other) -- rebuild this manager's persistent shapes as basic shapes over copies of the other manager's point lists
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00762AB0, 230 bytes (`ret 4`).
// Callees: vector<C3DVector> copy constructor @ 0x006F0810 (twice: the frame copy, then the shape's own list), operator new
// @ 0x00BFEA1A (the 0x2c-byte shape, then the 12-byte count block), free @ 0x00BFEA14 (the frame copy's storage),
// CTCShapeManager::AddNewShape(CCountedPointer<NShape::CShape>) @ 0x00762580 (by value); the count block holds the
// per-type deleter 0x00763A10 (as the landed CCountedPointer Reset 0x007642C0).
// Layout (retail 12-byte vectors): CTCShapeManager PersistantShapes +0x0c; NShape::CShape (vtable 0x0126A208) Owner +0x04,
// Points +0x08, a second point vector +0x14; NShape::CBasicShape (vtable 0x0126A31C, 0x2c bytes) Subdivisions +0x20
// (the landed CBasicShape ctor 0x00762440 is the out-of-line copy of the constructor inlined here).
// Shape: the point list is copied into a frame vector, `new CBasicShape(this, points)` inlines both constructors (vtable,
// owner, copied list, zeroed members), the counted pointer is built straight in AddNewShape's argument area through the
// raw-pointer constructor (`if (Data) Info = new block; else Info = 0;`, three exits), and the frame list is freed.
#include <stddef.h>
extern "C" void __cdecl free(void* block);          // 0x00BFEA14
void* operator new(size_t size);                    // 0x00BFEA1A
#include "engine/C3DVector.h"
struct CPointVector {                               // STLport vector<C3DVector>
    C3DVector* _M_start; C3DVector* _M_finish; C3DVector* _M_end_of_storage;
    CPointVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    CPointVector(const CPointVector& other);        // 0x006F0810
    ~CPointVector() { if (_M_start) free(_M_start); }
};
class CTCShapeManager;
struct CSubdivisionTriangle;
namespace NShape {
class CShape { public:                                     // vtable 0x0126A208
    virtual void v00();
    CTCShapeManager* Owner;                         // +0x04
    CPointVector Points;                            // +0x08
    CPointVector Edges;                             // +0x14
    CShape(CTCShapeManager* owner, const CPointVector& points) : Owner(owner), Points(points), Edges() { }
};
struct CSubdivisionPointer { CSubdivisionTriangle* Data; void* Info; };
struct CSubdivisionVector {                         // STLport vector<CCountedPointer<CSubdivisionTriangle>>
    CSubdivisionPointer* _M_start; CSubdivisionPointer* _M_finish; CSubdivisionPointer* _M_end_of_storage;
    CSubdivisionVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
};
struct CBasicShape : CShape {                       // vtable 0x0126A31C
    CSubdivisionVector Subdivisions;                // +0x20
    virtual void v00();
    CBasicShape(CTCShapeManager* owner, const CPointVector& points) : CShape(owner, points), Subdivisions() { }
};
}
// Caller port (LF6 link-first): the local CCPPointerInfo / CShapePointer count-block model retires onto the shared
// engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount / DeleteFunc / Data).
// FABLE_RETAIL_CCOUNTEDPOINTER: the raw-pointer constructor tests the stored member (`if (Data)`), as the local model did;
// the copy constructor and destructor stay declared only (COPY_DECL_ONLY / DTOR_DECL_ONLY), as the local model declared them;
// DeleteData 0x00763A10 (FableWin.pdb ?DeleteData@?$CCountedPointer@VCShape@NShape@@@@SIXPAX@Z, the landed row) is declared only
// (was the made-up, unresolved ?Destroy_00763a10@@YIXPAX@Z). AddNewShape 0x00762580 now takes the PDB parameter type
// (Ego_r.pdb / FableWin.pdb ?AddNewShape@CTCShapeManager@@QAEXV?$CCountedPointer@VCShape@NShape@@@@@Z; was UCShapePointer).
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_COPY_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#include "engine/CCountedPointer.h"
typedef CCountedPointer<NShape::CShape> CShapePointer;
class CTCShapeManager { public:
    virtual void v00();
    void*          ParentThing;                     // +0x04 (CTCBase)
    bool           ToBeRemoved;                     // +0x08
    bool           IsInGlobalUpdateTCs;             // +0x09
    unsigned char  _pad0a[2];
    CShapePointer* PersistantShapes_first;          // +0x0c
    CShapePointer* PersistantShapes_last;           // +0x10
    CShapePointer* PersistantShapes_end;            // +0x14
    CShapePointer* SelectedShape;                   // +0x18
    void AddNewShape(CShapePointer shape);          // 0x00762580
    void InitialiseFrom(const CTCShapeManager* other);
};

void CTCShapeManager::InitialiseFrom(const CTCShapeManager* other)
{
    for (CShapePointer* it = other->PersistantShapes_first; it != other->PersistantShapes_last; ++it) {
        CPointVector points(it->Data->Points);
        AddNewShape(CShapePointer(new NShape::CBasicShape(this, points)));
    }
}