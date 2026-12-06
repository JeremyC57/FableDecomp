# runs/rsI (agent BEH17, PRIORITY beh17): 0x0051EAB0 CThingManager::PreparePrimitivesForEngine without the reinterpret_cast
- Header (HEADERS/engine/CEnginePrimitivePrepareInfo.h, BEH16 HEADER_REQUESTS 1 granted in the rsM README, ruling 2): add-only opt-in
  `FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE` in the default (#else) form: `#include "engine/CInterpolationInfo.h"` and
  `CInterpolationInfo Interpolate; // +0x00` in place of `unsigned char Interpolate[0x34]` (both lines kept, #ifdef/#else). Ego_r.pdb
  types Interpolate as CInterpolationInfo +0x00 (0x34 bytes); non-const, so the class's implicit copy stays inline as retail
  (rep movsd + the CCamera copy ctor 0x0049D380). The three default-form static asserts moved 10 lines: pinned with
  FABLE_STATIC_ASSERT_AT(37/38/39, ...) at their old line numbers (same typedef names).
- Row: `#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE`; the `CInterpolationInfo& bulletTimeInterpolate =
  *reinterpret_cast<...>` local is gone; the two rescales write `bulletTimeInfo.Interpolate.Current/Last.WFInterpolate` directly.
- Grade (logs/vland_new.log): RELOCATION_MATCH PASS, strict headers + strict leaf. The object is byte-identical to HEAD's (comdatcmp:
  7 / 7 COMDATs identical incl. the leaf and ??0CEnginePrimitivePrepareInfo@@QAE@ABV0@@Z). pk_all EQ 1 NEQ 0 NOADDR 5 (as HEAD);
  vtgate2 GATE2 OK (no vftable); xcheck unchanged from HEAD (g_LatchForceResendPrimitives 0x013B8A14 unlanded global, as HEAD).
- hdrcheck2: `CHANGED engine/CEnginePrimitivePrepareInfo.h default=same[63] FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO=same[80]
  FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE=DIFF[63] FABLE_RETAIL_STEALTH_DRAW=same[80]` (the DIFF is the new macro).
  Includer proof (tools/incproof.sh over both BEH17 item-1 headers): 83 includers, 83 SAME / 0 DIFF / 0 ERR. The new macro is defined
  nowhere in the tree.
- No name change, no table change, no tracker move (EXPECTED_MOVES empty; trksim checked). land_check pre: claim-only FAIL; the
  no-claim copy PASSes (logs/).
