# run pkctr1 (agent NFB16, 2026-12-08): PKCTRRedblackTree self 0x00C19250 (R-NFB13-1, sub-run 1 of the pkctr family)

4 rows, all ACCEPT: the self 0x00C19250, its two EH funclets 0x012120AC / 0x012120B4, and its scalar deleting destructor 0x00C19660.
The QAE binders follow in pkctr2+ (runs/pkctr/evidence/CENSUS.tsv). One header opt-in: libpk/PKCTRList.h (add-only).

## Gates 1-3 (runs/pkctr/evidence, copied here)
- Gate 1, VTABLE.tsv: all 15 slots of retail 0x012B2F0C match the header's order through PKCContainer_00c17b70.
  Slot 14 is the deleting destructor 0x00C19660.
- Gate 2: no opt-in needed for the slot order.
- Gate 3, CENSUS.tsv: 56 landed rows reference a symbol bound to 0x00C19250, or define the made-up self. All 69 retail call sites into
  0x00C19250 are accounted for (51 owner functions).
  - 47 bind QAE: 46 on local models, plus B's 0x00C2CC60.
  - 5 bind UAE: B's 0x00C2CBD0 / 0x00C2D030, and the 3 libpk/CSegmentFile.h rows.
  - The self and its 2 funclets define `??1CListNode_00c19250@@QAE@XZ`.
  - 0x00C19660 calls an unbound free stand-in.

## Self respells
| address | was | now |
|---|---|---|
| 0x00C19250 | `??1CListNode_00c19250@@QAE@XZ` | `??1PKCTRRedblackTree@@UAE@XZ` (already bound to 0x00C19250, witness 0x00C2DBE0) |
| 0x012120AC / 0x012120B4 | `??1CListNode_00c19250@@QAE@XZ` | `??1PKCTRRedblackTree@@UAE@XZ` (funclets: graded symbol = the parent's; source unchanged) |
| 0x00C19660 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` | `??_GPKCTRRedblackTree@@UAEPAXI@Z` |

- Names: no PDB set has the class. Both names are descriptive, in DESCRIPTIVE_NAMES.tsv with basis `best-evidence:file-string+libpk-header`.
  - The self logs `.\PKCTRRedblackTree.cpp(79)`.
  - It stores vtable 0x012B2F0C, whose 15 slots match libpk/PKCTRRedblackTree.h.
- 0x00C19250 row:
  - Uses `#include "libpk/PKCTRRedblackTree.h"`, under the header's own gate `FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23`.
  - Builds its log line on the shared engine/CString.h, with FABLE_RETAIL_CSTRING_BUILDERS, FABLE_RETAIL_CSTRING_ALLOCCOPY and
    FABLE_RETAIL_CSTRING_DEFAULT_CTOR (existing opt-ins), and `g_pfnAssertHook` 0x0143BB2C. These were local stand-ins before.
  - Members used: Root, Sentinel, POwnedAllocator.
- 0x00C19660 row:
  - Includes the self's TU, like the funclet rows (the compiler emits the `??_G` with the vtable there).
  - `// Leaf: ??_GPKCTRRedblackTree@@UAEPAXI@Z`.
  - CATALOG_CHANGES gives it the TU's `/O2 /Oy /W3 /EHsc`, so its copy of the destructor keeps the EH frame. That copy is EQ at 0x00C19250.

## Header opt-in (HEADERS/libpk/PKCTRList.h, add-only)
- `FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE` defines `virtual ~PKCContainer_00c17b70() { }` inline. The default keeps the out-of-line declaration.
- Retail inlines this destructor:
  - the self stores the base vtable 0x012B2DB0 and returns;
  - retail ??_G 0x00C17AF0 is the 31-byte "empty virtual destructor" form;
  - no out-of-line ~PKCContainer is bound.
- ppid (evidence/PPID_includers.txt): all 266 landed sources / tests that transitively include libpk/PKCTRList.h preprocess identically.
  This covers B's libpk/CEventScript.h includers. The positive control (0x00C19250) differs.

## Grades (after-tables sandbox, evidence/GRADE_after_*.txt)
- Non-strict: all 4 RELOCATION_MATCH.
- Strict: all 4 RELOCATION_MATCH. HEAD strict was HEADER_POLICY for 0x00C19250 and 0x00C19660, so the self row is strict-clean (no R-NFB11-3 needed).
- 0x00C19660 warns STANDIN_LEAF until relabel.tsv is applied (catalog label CVtable_012b2f0c).

## Table (TABLE_CHANGES.tsv, all witnessed by 0x00C19250)
```
delete	??_7CListNode_00c19250@@6B@	012b2f0c	00c19250
add	??_7PKCTRRedblackTree@@6B@	012b2f0c	00c19250
delete	??_7CListBase_00c19250@@6B@	012b2db0	00c19250
add	??_7PKCContainer_00c17b70@@6B@	012b2db0	00c19250
```

## Other gates
- symeq (evidence/SYMEQ.txt):
  - `??_GPKCTRRedblackTree@@UAEPAXI@Z` has one hash across the 4 objects and is EQ at 0x00C19660, 30/30.
  - `??_GPKCContainer_00c17b70@@UAEPAXI@Z` has one hash across the 4 objects and is EQ at 0x00C17AF0, 31/31 (pk_all --addrs).
  - The landed 0x00C17AF0 row's symeq hash differs only by the names in the relocations (its self is the stand-in `??_GCVtable_012b2db0`: FLAGS).
  - The `??_E` spellings are weak externals that default to the `??_G`.
- Post simulation (evidence/POST_SIM.txt): 0 holds; the gained copies are NOADDR, reach n.
  - One R524-1 line per row remains: the reachable 10-byte `__ehhandler$` static, renamed with the self.
  - It is the same stub new v HEAD (evidence/EHHANDLER.txt: `mov eax,$T ; jmp ___CxxFrameHandler`).
  - Rename-only, the def60_c298 / nfb12 pkdtor precedent.
- vtgate2: "retail vftable not found" for both vftables, new and HEAD alike. libpk classes have no RTTI, so vtgate2 cannot locate
  0x012B2F0C / 0x012B2DB0; VTABLE.tsv is the manual slot check.
  - The emitted slot symbols (`?IsArray@PKCTRRedblackTree@@UAEHXZ` ...) are unbound. The slot rows still carry stand-in selves (DEBT D-NFB16-1).
- ppcheck: 4 same. purity: genuine, at HEAD and new. relsym: 29 UNDEF per object, all vtable slot symbols (see DEBT).
- Tracker (trkrun2, evidence/TRACKER_MOVES.txt): 0x00C19660 standin -> agree_descriptive; 0x012120AC / 0x012120B4 standin -> agree_unverified.
  - 0x00C19250 stays split_unknown, because the QAE binders still bind `??1PKCTRRedblackTree@@QAE@XZ`. It becomes single-spelling when pkctr2+ land.
- Witness (wit.sh): control 2/2 (funclets not graded); no derived adds.
- land_check pre: screen OK; it stops at the claim check (the coordinator's). lcrest: holds, results and stale all OK.
