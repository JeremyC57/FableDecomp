# CX1_CODAFREE_2: 34 GameCODA scalar deleting destructor rows call the SDK's CodaFree by the name the target row defines

CX1 link-first hand kit (group 3, unresolved without alias). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_CODAFREE_2.tsv`, `logs/edits.patch`). Built at 1ba99f4f9b. Gated at 1ba99f4f9b: `KIT_CX1_CODAFREE_2_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00C3C370 `_CodaFree` (was `?`).

**Headers.** No header change (the rows include the existing engine/CodaMemory.h).

**Rows.** Callee respell only. Each of the 34 rows declared the free routine as `AudioFree` or `free_engine`; the declaration is replaced by `#include "engine/CodaMemory.h"` and the call names CodaFree (`__cdecl` on both sides, call bytes unchanged). **Every row grades the same as at HEAD** (all 34 RELOCATION_MATCH before and after). Owners: 00c33170, 00c3c600, 00c3c810, 00c3cb00, 00c3cbb0, 00c3cfc0, 00c3e380, 00c3e3e0, 00c3e4f0, 00c3f090, 00c3f360, 00c3f690, 00c3f7d0, 00c449a0, 00c54780, 00c554c0, 00c554f0, 00c55520, 00c55550, 00c55580, 00c555b0, 00c55660, 00c55820, 00c565d0, 00c57440, 00c57d60, 00c5edf0, 00c5ef40, 00c6ac30, 00c6ad90, 00c6d350, 00c6e1d0, 00c6ecb0, 00c71cd0.
**Own selfs untouched.** The 34 rows keep their own scalar-deleting-destructor self spellings; those stay parked for the rule 3 decision (gthin).
**Ownership.** Coordinator ruling 2026-12-19: link-first work overrides the plan5 D4 parking; plan6 queue line `LF-CX1:CODAFREE_2` (348e0450be).
**STRONGDEF.txt trimmed (coordinator ruling 2026-12-19 09:15).** The gate passed every step and stopped only at step 10: the run file STRONGDEF.txt was 688 KB, all HEAD debt (6060 strong-v-strong pairs of the two stand-in selves the 34 parked rows share with other rows; 0 new, 0 clashes; the kit does not touch those selves). The run file now holds one summary line per stand-in; the full list is at $S/p9_cx1/strongdef_full/CX1_CODAFREE_2.STRONGDEF.txt and the gate regenerates it (`gd_gate.sh CX1_CODAFREE_2`, step 6b). Step 10's size check was re-run on the trimmed file (logs/land_check.log, the line marked `[step 10 re-run]`).

**Link items cleared (1).** group 3: with CX1_CODAFREE_1, 49 of the 50 rows that referenced 0x00C3C370 under made-up C++ spellings now reference `_CodaFree`, which the target row defines. Left: 0x00C3CD00 (reaches it through `delete` on a class operator).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 34 GameCODA scalar deleting destructor rows call the SDK's CodaFree by the name the target row defines, 34 rows, 0 tracker moves (CX1 kit CX1_CODAFREE_2)`
- Body: `Link-first group 3 (Codex-released): 34 GameCODA scalar deleting destructor rows that called the SDK free routine 0x00C3C370 as `AudioFree` / `free_engine` now call CodaFree through engine/CodaMemory.h. Callee respell only; every row grades as at HEAD and keeps its own self spelling. Built at 1ba99f4f9b: 0 moves expected (none).`
