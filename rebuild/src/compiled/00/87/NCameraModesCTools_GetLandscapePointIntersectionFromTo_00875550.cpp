// NCameraModes::CTools::GetLandscapePointIntersectionFromTo(const C3DVector& from, const C3DVector& to, C3DVector& hitPos, C3DVector& hitNormal, bool includeWater) const -- when the start point is below the ground (or water) height, snap it up and return the ground normal; otherwise intersect the segment with the world map using the landscape camera-blocking test
// Leaf: ?GetLandscapePointIntersectionFromTo@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1_N@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00875550, length 197 bytes (`ret 14h`).
// Callees: CWorld::PeekWorldMap (CWorld slot 13, +0x34), CWorldMap::GetGroundSizeZAt @ 0x0063A300,
// CWorldMap::GetWaterSizeZAt @ 0x0063A420, CWorldMap::GetGroundFaceNormalAt @ 0x0063AB10 (C3DVector by hidden pointer),
// CTools::GetIntersectionWithWorldMap @ 0x008751D0 with NCameraModes::IsLandscapeToBlockCameraBetween @ 0x00874F80 (`__fastcall`).
// Layout (Ego_r.pdb, as the landed CTools::FrameUpdate 0x00877D20): CTools CameraManager +0; CGameCameraManager World
// +0x74.
// Shape: the ground height is a named float homed in the dead `from` slot; the water height enters through a ternary
// over an inline by-value `HigherOf(water, ground)` (an if/assign stores and reloads the height; the ternary keeps it on
// the FPU for the compare and the `fstp` into hitPos.z); the fallback returns the call's bool via `setne`.
// Name fix (PLAN3 S2_CTOOLS): Ego_r.pdb 0x0085BD90 / FableWin.pdb 0x029C29F0
//   ?GetLandscapePointIntersectionFromTo@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1_N@Z (const, NCameraModes; was a non-const member of
//   a row-local global CTools). The callees take their PDB names: the private const
//   ?GetIntersectionWithWorldMap@CTools@NCameraModes@@ABE_NABVC3DVector@@0AAV3@1_NP6I_NABVCWorldMap@@002@Z@Z (was
//   ?GetIntersectionWithWorldMap@CTools@@QAE_NPBVC3DVector@@0PAV2@1_NP6I_NPAVCWorldMap@@002@Z@Z) and the test
//   ?IsLandscapeToBlockCameraBetween@NCameraModes@@YI_NABVCWorldMap@@ABVC3DVector@@1_N@Z (Ego_r 0x0085B710, the landed self of 0x00874F80;
//   was the global ?IsLandscapeToBlockCameraBetween@@YI_NPAVCWorldMap@@PBVC3DVector@@1_N@Z). Ported onto engine/NCameraModes_CTools.h
//   (opt-ins LANDSCAPEFROMTO, WORLDMAPINTERSECTION, CTOOLS_WORLD), engine/CWorld.h and engine/CWorldMap.h; the row-local models go.
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_LANDSCAPEFROMTO
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_WORLDMAPINTERSECTION
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_WORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_PASS22_WATERHEIGHT
#define FABLE_RETAIL_CWORLDMAP_GROUNDFACENORMAL
#include "engine/C3DVector.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

inline float HigherOf(float candidate, float current) { return candidate > current ? candidate : current; }

namespace NCameraModes {
bool __fastcall IsLandscapeToBlockCameraBetween(const CWorldMap& map, const C3DVector& from, const C3DVector& to, bool include_water);   // 0x00874F80

bool CTools::GetLandscapePointIntersectionFromTo(const C3DVector& from, const C3DVector& to, C3DVector& hitPos, C3DVector& hitNormal, bool includeWater) const
{
    const CWorldMap& map = GetWorld().PeekWorldMap();
    float ground = map.GetGroundSizeZAt(from);
    float height = includeWater ? HigherOf(map.GetWaterSizeZAt(from), ground) : ground;
    if (height > from.Z) {
        hitPos = from;
        hitPos.Z = height;
        hitNormal = map.GetGroundFaceNormalAt(hitPos);
        return true;
    }
    return GetIntersectionWithWorldMap(from, to, hitPos, hitNormal, includeWater, IsLandscapeToBlockCameraBetween) ? true : false;
}
}
