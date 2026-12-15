// NCameraModes::CTools::GetIntersectionWithWorldMap(const C3DVector& start, const C3DVector& end, C3DVector& position, C3DVector& normal, bool flag, bool (__fastcall *test)(const CWorldMap&, const C3DVector&, const C3DVector&, bool)) const -- march from start towards end in steps (0.5, shrinking by 10x on each hit) testing each step against the world map; each hit refines the end point and writes the midpoint and its ground normal; true when anything was hit (up to 100 steps / 4 hits)
// Leaf: ?GetIntersectionWithWorldMap@CTools@NCameraModes@@ABE_NABVC3DVector@@0AAV3@1_NP6I_NABVCWorldMap@@002@Z@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008751D0, length 713 bytes (`ret 0x18`).
// Callees: the world map, CameraManager.World (+0x74) -> CWorld::PeekWorldMap (virtual slot 13, +0x34); CWorldMap::GetGroundFaceNormalAt 0x0063AB10 (C3DVector by
//   hidden pointer); the caller's test (__fastcall). Constants: 1e-4f 0x0129BA3C, 1.0f 0x0122DED8, 0.1f 0x0122EE58, 0.5f 0x0122F59C,
//   0.0f 0x0122DEDC.
// Shape: `return hits > 0 ? true : false;` (the plain comparison zeroes eax before the setg); the hit arm resets
//   remaining to the initial start-end vector, so the loop runs on while the march has not passed the end.
// Name fix (agentNF23, queue land1011cy): 0x0063AB10 is ?GetGroundFaceNormalAt@CWorldMap@@QBE?AVC3DVector@@ABV2@@Z (Ego_r 0x006E7420 /
//   FableWin 0x024A4450), declared by engine/CWorldMap.h; was a local GetGroundFaceNormalAt(const C3DVector*) const.
// Name fix (PLAN3 S2_CTOOLS): Ego_r.pdb 0x0085B9B0 / FableWin.pdb 0x029C25D0
//   ?GetIntersectionWithWorldMap@CTools@NCameraModes@@ABE_NABVC3DVector@@0AAV3@1_NP6I_NABVCWorldMap@@002@Z@Z: a private const member of
//   NCameraModes::CTools taking the hit position / normal and the block test's operands by reference (was a public non-const member of a
//   row-local global CTools with pointer arguments). Ported onto engine/NCameraModes_CTools.h (opt-ins WORLDMAPINTERSECTION and the
//   CTOOLS_WORLD world getter, as 0x00877720) and engine/CWorld.h's PeekWorldMap; the row-local owner models go.
#include <math.h>
#pragma intrinsic(sqrt)
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_WORLDMAPINTERSECTION
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_WORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GROUNDFACENORMAL
#include "engine/C3DVector.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"                                           // GetGroundFaceNormalAt(const C3DVector&) const 0x0063AB10
inline float Dot(const C3DVector& a, const C3DVector& b) { return a.X * b.X + a.Y * b.Y + a.Z * b.Z; }

namespace NCameraModes {
bool CTools::GetIntersectionWithWorldMap(const C3DVector& start, const C3DVector& end, C3DVector& position, C3DVector& normal, bool flag,
                                         bool (__fastcall* test)(const CWorldMap&, const C3DVector&, const C3DVector&, bool)) const
{
    float step = 0.5f;
    const CWorldMap& map = GetWorld().PeekWorldMap();
    C3DVector direction = end - start;
    float lengthSquared = direction.GetSquaredMagnitude();
    if (lengthSquared < 0.0001f)
        return false;
    float length = (float)sqrt(lengthSquared);
    C3DVector from = start;
    C3DVector to = end;
    long hits = 0;
    long steps = 0;
    float invLength = 1.0f / length;
    direction.X *= invLength;
    direction.Y *= invLength;
    direction.Z *= invLength;
    C3DVector remaining;
    C3DVector initial = from - to;
    do {
        ++steps;
        C3DVector next = from + direction * step;
        if (test(map, from, next, flag)) {
            step *= 0.1f;
            to = next;
            remaining = initial;
            position = (to + from) * 0.5f;
            normal = map.GetGroundFaceNormalAt(position);
            ++hits;
        } else {
            from = next;
            remaining = from - to;
        }
    } while (steps < 100 && Dot(remaining, initial) > 0.0f && hits < 4);
    return hits > 0 ? true : false;
}
}
