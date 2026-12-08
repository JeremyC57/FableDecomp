# 0x007EDA90 header overlay (B12B run 17)

## engine/CBonusItemDef.h -- FABLE_RETAIL_CBONUSITEMDEF_STATGETTYPENAME (add-only, inside _VIRTUAL_MODEL)
Copied from the repo header at run time; default branch token-identical, no layout change.
- Adds `#include "fable_string.h"` (under the opt-in) and the inline `static CCharString __fastcall StatGetTypeName()
  { return CCharString("CBonusItemDef", -1); }` = FableWin.pdb ?StatGetTypeName@CBonusItemDef@@SI?AVCCharString@@XZ (0x01DE77B0;
  inline in release). The "CBonusItemDef" literal is the one the landed GetSubDef<CBonusItemDef> 0x007E1D30 builds. Same pattern as
  FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME. Needed by engine/CDefClassBase_GetSubDef.h's shared body (T::StatGetTypeName()).
- pin_asserts: pinned 25 (the FABLE_STATIC_ASSERT_AT line numbers below the insertion; no assert moved or changed).
