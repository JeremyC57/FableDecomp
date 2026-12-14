// CTargetPointFilter_FurtherFromPosThan::operator()(const CTargetPoint& point) -- true when the target point's TargetingPosition lies further than Range from *Pos (squared distance against Range squared)
// Retail: Fable.exe @ 0x00805920, 73 bytes. No callees.
// Layout: PDB CTargetPointFilter_FurtherFromPosThan (Pos +0, Range +4) and CTargetPoint (PThing +0, Index +8,
// TargetingPosition +0xc, FrameRejected +0x18); no engine headers, modelled locally with the PDB names.
// Shape: the delta (point - pos) is built field by field on the x87 stack (x, y, z); retail sums z*z + y*y first and
// adds x*x last. VC7.1 (no /Op) re-associates the float sum: `X*X + Y*Y + Z*Z` comes out (z*z + x*x) + y*y and
// `Z*Z + Y*Y + X*X` differs too; only the grouping `X*X + (Y*Y + Z*Z)` reproduces retail. `Range * Range` is compared
// against it (`fcompp ; test ah,5 ; jp`) and the bool is materialised per branch (`mov al,1` / `xor al,al`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00805920 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??RCTargetPointFilter_FurtherFromPosThan@?A0x58ed6966@@QBE_NABVCTargetPoint@NPlayerTargeting@@@Z
// FableWin module 262. The original argument is a const NPlayerTargeting::CTargetPoint reference.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "rebuild_abi.h"
#include "engine/CTargetPointFilters.h"

namespace {
// Fidelity: scaffolding, not retail. Take only the address of the inline
// predicate so VC7.1 emits the shared out-of-line member as a pick-any.
typedef bool (CTargetPointFilter_FurtherFromPosThan::*DistanceTest)(const NPlayerTargeting::CTargetPoint&) const;
DistanceTest ReferenceDistanceTest()
{
    return &CTargetPointFilter_FurtherFromPosThan::operator();
}
}
