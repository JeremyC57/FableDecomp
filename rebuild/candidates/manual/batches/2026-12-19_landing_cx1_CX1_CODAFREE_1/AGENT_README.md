# CX1_CODAFREE_1: fifteen GameCODA rows call the SDK's CodaFree (and one CodaMalloc) by the name the target rows define

CX1 link-first hand kit (group 3, unresolved without alias). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_CODAFREE_1.tsv`, `logs/edits.patch`). Built at 7dc2ab3cff. Gated at 7dc2ab3cff: `KIT_CX1_CODAFREE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00C3C370 `_CodaFree` (was `?`), 0x00C3C360 `_CodaMalloc` (was `?`).

**Headers.** No header change (the rows include the existing engine/CodaMemory.h).

**Rows.** Each caller declared the free routine under its own C++ name (`AudioFree`, `FreeAudioBlock`, `FreeBlock_...`, `FreeBuffer_...`, `MixerFree`, `ReleaseOwnedMemory`, `ReleaseStorage`, and class operator new / delete statics in 0x00C3C4E0). The declaration is replaced by `#include "engine/CodaMemory.h"` and the calls name CodaFree / CodaMalloc. `__cdecl` on both sides, so the call bytes are unchanged; every row keeps its HEAD grade (five rows grade only with their catalog flags, at HEAD and now). Owners: 00c33330, 00c3c450, 00c3c4e0, 00c3d0f0, 00c3d8b0, 00c3d910, 00c44170, 00c44550, 00c4f200, 00c5d610, 00c5d7f0, 00c5da40, 00c5ead0, 00c6a8b0, 00c775e0.
**Not here.** 34 more callers of 0x00C3C370 are scalar deleting destructor rows parked in plan5 `D4_shared_deleting_dtor` (reserved.py refuses them); their sources are prepared (CX1_CODAFREE_2) and wait for the coordinator's word. 0x00C3CD00 reaches it through `delete` on a class operator and is left as it is.
**Ownership.** Target is a Codex-released link-first item (CX1 list); the callers are binder rows (FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX").

**Link items cleared (2).** group 3: 15 rows stop referencing eight C++ spellings no row defines and reference `_CodaFree`, which 0x00C3C370 defines (0x00C3C4E0 also `_CodaMalloc`, 0x00C3C360). The item is not fully cleared until the 34 parked rows and 0x00C3CD00 follow.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: fifteen GameCODA rows call the SDK's CodaFree (and one CodaMalloc) by the name the target rows define, 15 rows, 0 tracker moves (CX1 kit CX1_CODAFREE_1)`
- Body: `Link-first group 3 (Codex-released): fifteen GameCODA rows that called the SDK free routine 0x00C3C370 under eight made-up C++ names now call CodaFree through engine/CodaMemory.h, the C name the target row defines; 0x00C3C4E0 also calls CodaMalloc 0x00C3C360 by name. Built at 7dc2ab3cff: 0 moves expected (none).`
