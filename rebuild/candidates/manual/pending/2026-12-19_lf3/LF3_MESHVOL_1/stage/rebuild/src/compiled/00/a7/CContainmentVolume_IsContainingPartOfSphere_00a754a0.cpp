// CContainmentVolume::IsContainingPartOfSphere(const C3DVector& point, float radius) const -- wrap the sphere in a CIsContainingPartOfSphere functor and run the partial-overlap plane test
// Leaf: ?IsContainingPartOfSphere@CContainmentVolume@@QBE_NABVC3DVector@@M@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A754A0, length 49 bytes (+ int3 padding).
// Callee: CContainmentVolume::IsContaining<CIsContainingPartOfSphere>(const CIsContainingPartOfSphere&) const @ 0x00A757F0.
// Catalog label "CTCHeroStats::AddHousePosition" is propagated: the body follows IsContainingSphere (0x00A75460),
// precedes CContainmentVolume::LoadBinary (0x00A754E0) and calls the
// IsContaining<CIsContainingPartOfSphere> template on the unchanged `this`; the Ego_r PDB names the method
// ?IsContainingPartOfSphere@CContainmentVolume@@QBE_NABVC3DVector@@M@Z.
// Name (LF3 link-first, 2026-12-19, kit LF3_MESHVOL_1): the row now defines that PDB spelling on the shared header (opt-in
//   FABLE_RETAIL_CCONTAINMENTVOLUME_SPHERETESTS), the one its caller 0x00A2E730 binds; the template callee keeps its landed binding.
// PDB: CIsContainingPartOfSphere = { C3DVector Point; float Radius } (16 bytes). The functor is built in a
// 16-byte frame (`sub esp,10h`): the point copied as three dwords through edx/eax, the radius moved as
// a dword (a plain float copy needs no FPU), then passed by address; the bool comes back in al
// untouched. Same shape as the landed IsContainingPoint (0x00A75430).
#define FABLE_RETAIL_CCONTAINMENTVOLUME_SPHERETESTS
#include "engine/CContainmentVolume.h"

#include "engine/C3DVector.h"

class CIsContainingPartOfSphere { public:
    C3DVector Point;
    float     Radius;
    CIsContainingPartOfSphere(const C3DVector& point, float radius) : Point(point), Radius(radius) { }
};

struct CContainmentVolume_Methods : CContainmentVolume {
    bool IsContaining(const CIsContainingPartOfSphere& functor) const;    // IsContaining<CIsContainingPartOfSphere> @ 0x00A757F0
};

bool CContainmentVolume::IsContainingPartOfSphere(const C3DVector& point, float radius) const
{
    return static_cast<const CContainmentVolume_Methods*>(this)->IsContaining(CIsContainingPartOfSphere(point, radius));
}