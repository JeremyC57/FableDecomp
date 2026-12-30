// CGetBestTargetInDirection::operator()(const CTargetPoint& point) -- search functor: take the XY direction from the base position to the target point (normalised when not degenerate) and keep the point when it lies on the requested side of the test line and points more along it than the best so far
// Leaf: ??RCGetBestTargetInDirection@?A0x1c5f92e2@@QAEXABVCTargetPoint@NPlayerTargeting@@@Z
// Naming (R1, 2026-12-24): the self was ??RCGetBestTargetInDirection@@QAEXPAUCTargetPoint@@@Z.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00805A90, length 263 bytes, `ret 4`.
// Callees: C3DVector::AccurateNormalise @ 0x00A14440. Globals: the length tolerance @ 0x0129BA3C (1e-4f, an extern float: squared
//   from memory), float pool 0x0122DEDC = 0.0f.
// Layout = Ego_r.pdb CGetBestTargetInDirection (28 bytes): BasePos (C3DVector*) +0, TestLine +4, Direction +0x10,
//   PBestTargetPoint +0x14, CosThetaBestAngle +0x18; CTargetPoint TargetingPosition +0xc.
// Shape: the squared length and the cosine are `+=` chains in retail's term order (Y, Z, X for the dot product);
//   the XY delta is a C3DVector local (Z = 0 stored with an immediate) whose Y stays on the x87 stack; the cosine is
//   homed in the dead `point` slot; the side test is `Direction > 0 && side > 0` else `Direction <= 0 && side <= 0`,
//   each arm with its own best-cosine compare and store.
#include "engine/C3DVector.h"
extern const float DELTA_NOTIONAL_ZERO; // 0x0129BA3C (1e-4f)
namespace NPlayerTargeting { class CTargetPoint { public:
    unsigned char _pad00[0xc];                          // PThing (CIntelligentPointer<CThing>), Index
    C3DVector TargetingPosition;                        // +0x0c
}; }
using NPlayerTargeting::CTargetPoint;
namespace {
class CGetBestTargetInDirection { public:
    const C3DVector* BasePos;                           // +0x00
    C3DVector        TestLine;                          // +0x04
    float            Direction;                         // +0x10
    const CTargetPoint* PBestTargetPoint;                  // +0x14
    float            CosThetaBestAngle;                 // +0x18
    void operator()(const CTargetPoint& point);
};

void CGetBestTargetInDirection::operator()(const CTargetPoint& point)
{
    C3DVector delta(point.TargetingPosition.X - BasePos->X, point.TargetingPosition.Y - BasePos->Y, 0.0f);
    float lengthSquared = delta.X * delta.X;
    lengthSquared += delta.Y * delta.Y;
    if (lengthSquared > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
        delta.AccurateNormalise();
    float cosTheta = delta.Y * TestLine.Y;
    cosTheta += delta.Z * TestLine.Z;
    cosTheta += delta.X * TestLine.X;
    float side = delta.Y * TestLine.X - delta.X * TestLine.Y;
    if (Direction > 0.0f && side > 0.0f) {
        if (cosTheta > CosThetaBestAngle) {
            PBestTargetPoint = &point;
            CosThetaBestAngle = cosTheta;
        }
    } else if (Direction <= 0.0f && side <= 0.0f) {
        if (cosTheta > CosThetaBestAngle) {
            PBestTargetPoint = &point;
            CosThetaBestAngle = cosTheta;
        }
    }
}
}
