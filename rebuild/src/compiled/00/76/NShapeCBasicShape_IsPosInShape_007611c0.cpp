// NShape::CBasicShape::IsPosInShape(const C3DVector& pos) -- true when any subdivision triangle contains the position
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007611C0, length 55 bytes (+ int3 padding).
// Callees: NShape::CSubdivisionTriangle::IsPosInShape (virtual slot 4, +0x10) on each element.
// Vtable 0x0126A31C (rtti-vtables.tsv: NShape::CBasicShape, slot 4 = this function).
// Shape: the member at +0x20 is a retail (VC6 Dinkumware, 12-byte) vector of 8-byte
// CCountedPointer<CSubdivisionTriangle> {object, count block}; the loop walks first..last and
// re-reads `last` after each virtual call (the callee may touch the container). The result is
// `unsigned char` (retail `xor al,al` / `mov al,1`, no `xor eax,eax`).
// Leaf: ?IsPosInShape@CBasicShape@NShape@@UBE_NABVC3DVector@@@Z
// P4A_R11B5: the PDB's const bool virtual (Ego_r + FableWin ?IsPosInShape@CBasicShape@NShape@@UBE_NABVC3DVector@@@Z; R11b + R11c: vftable
//   0x0126A31C slot 4, common base NShape::CShape slot 4 = _purecall, sibling anchor 0x007610D0 ?IsPosInShape@CCircleShape@NShape@@UBE_NABVC3DVector@@@Z);
//   was the stand-in UAEE (non-const, unsigned char). A bool return is the same `xor al,al` / `mov al,1`.
#include "engine/C3DVector.h"

namespace NShape {

class CSubdivisionTriangle { public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool IsPosInShape(const C3DVector& pos) const;      // slot 4
};

#include "engine/CCountedPointer.h"

template <class T>
struct CRetailVector {                          // VC6-era Dinkumware vector: first / last / end
    T* first;
    T* last;
    T* end;
};

struct CBasicShape {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool IsPosInShape(const C3DVector& pos) const;      // slot 4
    unsigned char _pad[0x1c];                                   // +0x04..+0x1f (CShape body, points)
    CRetailVector< CCountedPointer<CSubdivisionTriangle> > Subdivisions;   // +0x20
};

bool CBasicShape::IsPosInShape(const C3DVector& pos) const
{
    for (CCountedPointer<CSubdivisionTriangle>* p = Subdivisions.first; p != Subdivisions.last; ++p) {
        if (p->Data->IsPosInShape(pos))
            return true;
    }
    return false;
}

}