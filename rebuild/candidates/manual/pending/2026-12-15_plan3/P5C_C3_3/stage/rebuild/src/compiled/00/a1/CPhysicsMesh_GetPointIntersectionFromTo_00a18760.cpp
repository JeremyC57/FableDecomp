// Leaf: ?GetPointIntersectionFromTo@CPhysicsMesh@@QBE_NABVC3DVector@@0AAVCMeshIntersectionData@@@Z
// CPhysicsMesh::GetPointIntersectionFromTo(const C3DVector& from, const C3DVector& to, CMeshIntersectionData& data) -- bounding-box pre-test, then the segmentation or the full-collision intersection
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A18760, length 95 bytes.
// Identity: Ego_r.pdb `?GetPointIntersectionFromTo@CPhysicsMesh@@QBE_NABVC3DVector@@0AAVCMeshIntersectionData@@@Z`
// (and the callees' mangled names: HasBoundingBoxIntersectedFromTo `QBE_NMABVC3DVector@@0@Z`, the
// two private `ABE_N...` intersection helpers).
// Callees: HasBoundingBoxIntersectedFromTo(float, const C3DVector&, const C3DVector&) @ 0x00A17690,
// GetPointIntersectionFromToUsingSegmentation @ 0x00A177A0, GetPointIntersectionFromToUsingFullCollision
// @ 0x00A17F80 (all __fastcall on this mesh), the global enable byte @ 0x013984D0, the segmentation
// counted pointer's object at +0xB4.
// Shape: `bool result = false;` assigned from either intersection call inside the pre-test's success branch (the false
// result lives in bl across the pre-test call; the two calls stay tail calls); the pre-test's float tolerance is the
// literal 0.0f (`push 0`). Retail keeps `this` in edx across the pre-test call because HasBoundingBoxIntersectedFromTo
// is compiled above the caller in the same TU and never touches edx (VC7.1 callee register-usage knowledge): its real
// body is written out below and reproduces 0x00A17690 byte for byte (centre via an inline GetCentre()).
// Layout: Ego_r.pdb CPhysicsMesh BoundingBox (C3DBoundingBox MinCoord/MaxCoord) sits at +0xA0 and RootSegment at +0xD0;
// retail reads them at +0x84 / +0xB4 (0x1C smaller ahead of them), so the class is modelled locally.
#include "engine/C3DVector.h"
class C3DBoundingBox { public:
    C3DVector MinCoord, MaxCoord;
    C3DVector GetCentre() const { return (MinCoord + MaxCoord) * 0.5f; }
};
extern "C" double __cdecl fabs(double x);
#pragma intrinsic(fabs)
class CMeshIntersectionData;
class CIPhysicsFacesSegmentBase;
extern bool GUseSegmentationPhysics;   // 0x013984D0

class CPhysicsMesh { public:
    unsigned char              _pad00[0x84];
    C3DBoundingBox             BoundingBox;            // +0x84 (PDB +0xA0; retail's three vector maps are smaller)
    unsigned char              _pad9c[0xb4 - 0x9c];
    CIPhysicsFacesSegmentBase* m_pSegmentation;        // +0xb4 (counted pointer's object)
    bool HasBoundingBoxIntersectedFromTo(float tolerance, const C3DVector& from, const C3DVector& to) const;            // 0x00A17690
private:   // NF34: Ego_r.pdb + FableWin.pdb spell both helpers private (ABE)
    bool GetPointIntersectionFromToUsingSegmentation(const C3DVector& from, const C3DVector& to, CMeshIntersectionData& data) const;   // 0x00A177A0
    bool GetPointIntersectionFromToUsingFullCollision(const C3DVector& from, const C3DVector& to, CMeshIntersectionData& data) const;  // 0x00A17F80
public:
    bool GetPointIntersectionFromTo(const C3DVector& from, const C3DVector& to, CMeshIntersectionData& data) const;
};

// Same-TU body of HasBoundingBoxIntersectedFromTo @ 0x00A17690 (retail's TU, above the caller): it never touches edx,
// so VC7.1 keeps `this` there across the call, as retail does.
__declspec(noinline) bool CPhysicsMesh::HasBoundingBoxIntersectedFromTo(float tolerance, const C3DVector& from, const C3DVector& to) const
{
    C3DVector centre = BoundingBox.GetCentre();
    C3DVector half = (BoundingBox.MaxCoord - BoundingBox.MinCoord) * 0.5f;
    C3DVector delta = to - from;
    float dx = (float)fabs(delta.X) + 50.0f;
    float dy = (float)fabs(delta.Y) + 50.0f;
    if (from.X - tolerance - dx < centre.X + half.X &&
        from.Y - tolerance - dy < centre.Y + half.Y &&
        dx + from.X + tolerance > centre.X - half.X &&
        dy + from.Y + tolerance > centre.Y - half.Y)
        return true;
    return false;
}

bool CPhysicsMesh::GetPointIntersectionFromTo(const C3DVector& from, const C3DVector& to, CMeshIntersectionData& data) const
{
    bool result = false;
    if (HasBoundingBoxIntersectedFromTo(0.0f, from, to)) {
        if (GUseSegmentationPhysics && m_pSegmentation)
            result = GetPointIntersectionFromToUsingSegmentation(from, to, data);
        else
            result = GetPointIntersectionFromToUsingFullCollision(from, to, data);
    }
    return result;
}