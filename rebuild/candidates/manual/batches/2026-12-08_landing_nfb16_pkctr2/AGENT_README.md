# run pkctr2 (agent NFB16, 2026-12-08): PKCTRRedblackTree QAE binders -> libpk/PKCTRRedblackTree.h (pkctr family)

15 binder-only ports, all ACCEPT with the self unchanged; no header change (HEADERS/ empty: pkctr1's libpk/PKCTRList.h opt-in is already landed
and these rows do not use it); TABLE_CHANGES empty.

## What changes
- Each row's local `PKCTRRedblackTree` model is replaced by the shared header class: `#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23` +
  `#include "libpk/PKCTRRedblackTree.h"`, in the same place (tools/pkport.py; the member declarations are untouched). The local models were
  4-byte or opaque 0x28-byte non-virtual stand-ins; the tree is the last member or a pointer-held member in every row, so no offset moves.
- The out-of-line tree destructor 0x00C19250 is called by its landed self spelling `??1PKCTRRedblackTree@@UAE@XZ` (pkctr1); was `??1PKCTRRedblackTree@@QAE@XZ`.
  `??1PKCTRRedblackTree@@UAE@XZ -> 00c19250` is already in reloc_bindings, so no add.
- R-NFB13-1: no local model became virtual; the shared header carries the virtual-ness.

## Grades (evidence/GRADE_*.txt; the after-tables sandbox, GRADE_after_*.txt, agrees)
- Non-strict: all 15 RELOCATION_MATCH (HEAD: same).
- Strict: HEAD was HEADER_POLICY for all 15. New: 0x00C0ECE0 / 0x00C14F90 RELOCATION_MATCH (improved); 0x00C09380 / 0x00C22520 HEADER_POLICY (other local classes: CSoundSystem, CSoundEventSet, ... not this run's); the other 11 LEAF_MISMATCH: their header policy now passes and the strict leaf check fails on their pre-existing stand-in selves (??1CVtable_012b....@@QAE@XZ). The strict-leaf-only grade (LANDVERIFY_STRICT_LEAF=1 alone) is identical HEAD v new for all 15.
- R-NFB11-3: binder-only port; strict no longer differs from HEAD in any way traceable to this run (the strict-leaf-only grade is identical
  HEAD v new), so the run lands non-strict.

## Other gates
- pk_all new v HEAD (gates.sh): same verdict counts per object, no new NEQ, no gained named copy (only `$L` labels renumber).
- Post simulation (evidence/POST_SIM.txt): 0 holds.
- relsym: same problems at HEAD and new (RELSYM.txt v RELSYM_HEAD.txt). ppcheck: all same. purity: genuine/genuine.
- vtgate2 / vtmi: the outputs are byte-identical new v HEAD for every row (BAD lines at HEAD are stand-in slot names of the owning classes).
- Tracker: no moves; 0x00C19250 stays split_unknown until B's 0x00C2CC60 stops binding QAE (R-NFB16-1).
- land_check pre: screen OK, stops at the claim check; lcrest: holds / results / stale OK.

- Witness: control 60/61. The one NOT_REPRODUCED line (`??1CSoundEventManager@@UAE@XZ 00c13470`, witness 0x00C09380) is pre-existing:
  HEAD's 0x00C09380 also calls ~CSoundEventManager through a local non-virtual model (QAE). Not this run's (FLAGS F-NFB16-8).
- HAND_TABLE_CHANGES: `rewitness ??1PKCTRRedblackTree@@QAE@XZ 00c19250 00c0a160 -> 00c2cc60`. 0x00C0A160 (this run) was the QAE line's
  witness; once pkctr2-4 land, B's 0x00C2CC60 (R-NFB16-1) and the held 0x00C46860 (H-NFB16-1) are the only callers of the QAE spelling.
