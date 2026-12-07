# runs/ic: CTCInventory::Copy 0x00583A6D, which retires one of the two stale `?Copy@CTCInventoryBase@@` lines at 0x005BFB96

One row, a full port, strict headers + strict leaf, RELOCATION_MATCH PASS. No header changed.

- **The port** uses engine/CTCInventory.h `ORIGINAL_COMPLETE_CLASS_PASS22` with the complete-method NInventory_CTCInventoryBase.h set and
  `FABLE_RETAIL_STLP_VECTOR_ASSIGN`.
  - Without VECTOR_ASSIGN, `QuickAccessItems = ...` compiles to three `movsd`: the vector has no user operator=.
  - With it, the call goes to vector<long>::operator= 0x00454886, as in retail.
  - The self moves from `?Copy@CTCInventory@@QAEXPBVCTCBase@@@Z` to the Ego_r + FableWin `?Copy@CTCInventory@@UAEXABVCTCBase@@@Z`.
- **TABLE_CHANGES:** delete `?Copy@CTCInventoryBase@@QAEXPBVCTCBase@@@Z` (005bfb96, witness 00583a6d). The other stale line,
  `?Copy@CTCInventoryBase@@UAEXPBU1@@Z` (witness 005f3dc6), stays until 0x005F3DC6 is ported (RULINGS_NEEDED R45-3). The coordinator's
  derived slot line for 0x005BFB96 therefore still conflicts.
- relsym 0 problems; pk: nothing NEQ in the new object. Census: see NOTES. land_check pre stops only at the claim; lcrest PASS.
