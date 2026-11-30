// CPlane::GetIntersectionWithLine(const C3DVector& point, const C3DVector& direction, C3DVector& intersection) -- intersect the line point + t*direction with the plane; false when the line is parallel to it
// Leaf: ?GetIntersectionWithLine@CPlane@@QBE_NABVC3DVector@@0PAV2@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A422C0, 165 bytes, `ret 0Ch`.
// Callees: none (float constant 0.0f at 0x0122DEDC).
// Shape: CPlane = Normal (C3DVector) +0, Distance +0xC (Ego_r.pdb, as the landed CPlane::Initialise 0x00A42140).
//   denominator = Normal . direction; the parallel test is `if (denominator != 0.0f) { ... return true; } return false;`
//   (`fucompp ; test ah,44h ; jnp` to the false exit at the end, which pops the denominator); t = (Distance - Normal . point) / denominator; the result is built as C3DVector temporaries
//   (`direction * t`, then `+ point`) and copied into `intersection` dword by dword (the 0x18-byte frame holds the
//   two spilled scaled components and the sum).
#include "engine/C3DVector.h"
inline float DotProduct(const C3DVector& a, const C3DVector& b) { return a.X * b.X + a.Y * b.Y + a.Z * b.Z; }
inline float DotProductByValue(C3DVector a, const C3DVector& b) { return a.X * b.X + a.Y * b.Y + a.Z * b.Z; }

// NF533 (2026-11-30): the row-local class ported onto engine/CPlane.h under its opt-in FABLE_RETAIL_CPLANE_LINE (Normal +0x00,
//   Distance +0x0C; Ego_r ?GetIntersectionWithLine@CPlane@@QBE_NABVC3DVector@@0PAV2@@Z, the out-parameter a pointer, the spelling
//   the landed caller 0x0063BBC0 binds).
#define FABLE_RETAIL_CPLANE_LINE
#include "engine/CPlane.h"

bool CPlane::GetIntersectionWithLine(const C3DVector& point, const C3DVector& direction, C3DVector* intersection) const
{
    float denominator = DotProduct(Normal, direction);
    if (denominator != 0.0f) {
        float t = (Distance - DotProductByValue(point, Normal)) / denominator;
        *intersection = direction * t + point;
        return true;
    }
    return false;
}