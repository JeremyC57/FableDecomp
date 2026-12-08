# Run invdef (DEF61, D60-5): an add-only opt-in so one TU takes CInventoryDef's FULL model and the base's PASS22 enums together

D60-5 (`batches/2026-12-08_landing_def60_inv/AGENT_DEBT.tsv`): engine/CInventoryDef.h under FABLE_RETAIL_CINVENTORYDEF_FULL (or
FABLE_RETAIL_CINVENTORYDEF_TRANSFER) declares an empty stub `namespace NInventory { enum EInventoryIdentifier { }; }`. The real enum
(Ego_r enumerators) is in engine/NInventory_CTCInventoryBase.h's FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22 block,
so a TU that takes both fails with C2011 (probe p1). Header-only run: no rows, no tables, no tests.

## Change (HEADERS/engine/CInventoryDef.h, add-only)
New opt-in macro **FABLE_RETAIL_CINVENTORYDEF_BASE_ENUMS**, inside the existing FULL / TRANSFER block. When defined, the header skips the
stub and includes engine/NInventory_CTCInventoryBase.h for the real enum. It `#error`s if PASS22 is not defined too, because the real enum
lives in that block. Without the macro the header is byte-for-byte the old text. Both enums are 4 bytes, so `InventoryIdentifier`
(+0x1F0) does not move.

D60-5's own suggestion was to guard the stub with `!defined(..._PASS22)`. That one is not add-only: it changes any TU that defines PASS22
and FULL / TRANSFER but never includes the base header. So a new macro was used instead.

## Gates (evidence/)
| gate | result |
|---|---|
| hdrcheck2 | CHANGED engine/CInventoryDef.h: default and every single opt-in macro (11, the new one included) = same |
| ppid | all 13 landed sources / tests that transitively include engine/CInventoryDef.h preprocess identically (clang -E -P, worktree v overlay); positive control: probe p2 (defines the macro) differs |
| probes | p1 (HEAD headers + PASS22) C2011; p2 / p3 (run header + PASS22 + the macro, both include orders) compile, and 0x00591E8C CTCInventory::GlobalUpdate stays EQ to retail (214 bytes) |

No current includer defines the macro, so nothing moves and nothing needs regrading. A later port can switch 0x00591E8C or a CTCInventory
row onto PASS22 by adding `#define FABLE_RETAIL_CINVENTORYDEF_BASE_ENUMS`. Using it is optional; it was left out of this run. Rulings needed: none.
