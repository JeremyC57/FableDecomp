# runs/tm (DEF37 scope 2): 0x00525D90 onto stlport/fable_containers.h (R35-1 debt) + the 0x004CD9D0 comment -- READY pending R37-2

| row | self (unchanged) | grade |
|---|---|---|
| 0x00525D90 CThingManager::OnLevelUnload (74 B) | `?OnLevelUnload@CThingManager@@QAEXJ_N@Z` | RELOCATION_MATCH PASS non-strict and strict leaf; strict headers HEADER_POLICY (row-local CThingManager, as at HEAD) |
| 0x004CD9D0 _Vector_base<unsigned long>(n, a) (56 B) | `??0?$_Vector_base@KV?$allocator@K@std@@@std@@QAE@IABV?$allocator@K@1@@Z` | RELOCATION_MATCH PASS non-strict, strict headers + strict leaf |

- 0x00525D90: the row-local STLport model (its allocate dropped the `n != 0` test) is replaced by `#include "stlport/fable_containers.h"`.
  pk_all HEAD -> new: `_Vector_base<long>(n, a)` 0x0050FA40 NEQ 47/56 -> EQ 56; `vector<long>(n, v, a)` 0x00512630 NEQ 85/91 -> EQ 91;
  `~vector<long>` 0x00CD2D0B EQ -> EQ. This retires runs/vb's DEBT.tsv line for 0x00525D90 (landing def36_vb). The strong
  `OnLevelsUnload` 0x00525CD0 "analysis-only nonescaping callee context" (NEQ 83/179 at HEAD, 91/179 now, leaf-called) is the HEAD device,
  unchanged in text; without it the leaf is 31 instructions against 27 (measured), so it stays (debt as at HEAD, EXTRA_RULES nf203).
  The class stays row-local: engine/CThingManager.h is the BEH lane's and declares neither function (HEADER_REQUESTS.tsv). R37-2.
- 0x004CD9D0: comment only ("folded; byte twin of the landed _Vector_base<void*>" was wrong after R35-1: retail keeps the COMDATs apart, and
  0x0050FA40 is `_Vector_base<long>`), plus the Leaf line as the full self spelling (the prefix `??0?$_Vector_base@` failed strict leaf:
  LEAF_MISMATCH). Bytes unchanged.
- Gates: no compile warnings beyond the HEAD SHARED_HEADER_AVAILABLE; relsym 0 problems; pk_all (evidence/); ppcheck same x2. No table
  change, no header change. Tests: the landed standalone tests, unchanged.
