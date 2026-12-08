# run pkctr4 (agent NFB16, 2026-12-08): PKCTRRedblackTree QAE binders -> libpk/PKCTRRedblackTree.h (pkctr family)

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
- Strict: HEAD was HEADER_POLICY for all 15. New: all 15 LEAF_MISMATCH: the header policy now passes and the strict leaf check fails on their pre-existing stand-in selves (??1CVtable_012b....@@QAE@XZ and the like). The strict-leaf-only grade (LANDVERIFY_STRICT_LEAF=1 alone; evidence/STRICT_LEAF_*.txt) is identical HEAD v new for all 15.
- R-NFB11-3: binder-only port; strict no longer differs from HEAD in any way traceable to this run (the strict-leaf-only grade is identical
  HEAD v new), so the run lands non-strict.

## Other gates
- pk_all new v HEAD (gates.sh): same verdict counts per object, no new NEQ, no gained named copy (only `$L` labels renumber).
- Post simulation (evidence/POST_SIM.txt): 0 holds.
- relsym: same problems at HEAD and new (RELSYM.txt v RELSYM_HEAD.txt). ppcheck: all same. purity: genuine/genuine.
- vtgate2 / vtmi: the outputs are byte-identical new v HEAD for every row (BAD lines at HEAD are stand-in slot names of the owning classes).
- Tracker: no moves; 0x00C19250 stays split_unknown until B's 0x00C2CC60 stops binding QAE (R-NFB16-1).
- land_check pre: screen OK, stops at the claim check; lcrest: holds / results / stale OK.

- Witness: control 23/23 table lines reproduced (leaf too); 0 of 15 rows miss a pair; no add lines. The 5 same-witness `other_spelling`
  pairs (0x00C37DA0 x2, 0x00C44F80, 0x00C473F0 x2: helper callees bound under another landed self spelling) are HEAD's, not this run's.
- No HAND_TABLE_CHANGES (pkctr2 rewitnesses the QAE line to 0x00C2CC60). Lands after pkctr2 (independent of pkctr3).

## Held: 0x00C46860 (HELD.tsv H-NFB16-1)
The region-map destructor defines its own `template <class T> class PKCTRList : public CPKList` (vtable 0x012B7DF8, impl pointer +4 ->
embedded tree +8). libpk/PKCTRRedblackTree.h pulls in libpk/PKCTRList.h, whose `PKCTRList<T>` derives from CTypedListBase and has no
embedded tree, so the binder port does not compile (a redefinition). Porting the row onto the header's PKCTRList<T> changes the root
vtable's spelling (??_7CPKList@@6B@ -> ??_7CTypedListBase@@6B@) and needs a place for the embedded tree (a concrete derived list),
which is a header-shape decision, not a binder port. Its sibling 0x00C46D30 (the out-of-line ~ of the same list, vtable 0x012B7DF8)
ports cleanly here because it models the list without the name PKCTRList.
