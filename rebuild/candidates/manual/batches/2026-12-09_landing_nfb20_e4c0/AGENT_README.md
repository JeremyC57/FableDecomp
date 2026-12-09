# run e4c0 (agent NFB20, 2026-12-09): 0x00C3E4C0 -> ??1CSalSwBuffer@@UAE@XZ with its 7 referencers (R-NFB19-2; PRIORITY nfb6)

8 rows, all ACCEPT. Every row is RELOCATION_MATCH + test PASS under both non-strict and strict headers + strict leaf, at HEAD and new alike.
Base: wt_BEH69 at d8ec75b989. The 16 orig files, engine/CSalSwBuffer.h, engine/CCodaObjectBase.h and every reloc_bindings line on these
addresses are identical in main at bb6f7891e7, and the run shares no file with nfb20. No header change.

## Self
| address | was | now | basis |
|---|---|---|---|
| 00c3e4c0 | ??1T@@QAE@XZ (no self_symbols line; catalog SetMemberConst_00c3e4c0) | ??1CSalSwBuffer@@UAE@XZ | one-source:gamecoda-sdk (inline pick-any dtor) |
- Row: `#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR`, `#include "engine/CSalSwBuffer.h"`, `CSalSwBuffer::~CSalSwBuffer() {}` (NFB19's probe).
- The TU also emits pick-any copies of `??1CCodaObjectBase@@UAE@XZ` (EQ 0x00C3C830), `??_GCCodaObjectBase@@UAEPAXI@Z` and `??_7CCodaObjectBase@@6B@`.
  - evidence/SYMEQ.txt: ??_G is 31 bytes EQ v retail 0x00C3C840; ??1 is 7 bytes EQ v 0x00C3C830; the leaf is EQ v 0x00C3E4C0.
  - Accepted per R-NFB19-2 as T3 debt (DEBT D-NFB20-1). In pk the ??_G is NOADDR, because 0x00C3C840's self is still the placeholder
    ??_GCVtable_012b5868 (the optional respell; see stage).
- SELF_SYMBOLS: 1 line, which inserts. relabel: CSalSwBuffer ~CSalSwBuffer. DESCRIPTIVE_NAMES: 1 line (no line for 00c3e4c0 at HEAD).
- Test: HEAD's, unchanged (`PASS_00c3e4c0`).

## Binders
| row | change |
|---|---|
| 0x00C5D0C0 | `?Dtor_00c3e4c0@T@@QAEXXZ` -> `??1CSalSwBuffer@@UAE@XZ`. It is a qualified (non-virtual) explicit destructor call through engine/CSalSwBuffer.h. The self keeps the stand-in ?VecDel@T@@ (really ??_GCSalSwBuffer; the plan keeps it for now). |
| 0x0122AE40 / 0x0122AE50 | `?Invoke_00c3e4c0@AutoTinyThunkTarget@@QAEXXZ` -> `??1CSalSwBuffer@@UAE@XZ`. The atexit thunks view the static as the buffer through a cast. The statics keep `g_AutoTinyThunkObject_0143bf88 / _68`, so their respell stays step 03. |
| 0x01215208 / 0x01216168 / 0x012161F8 / 0x012162F8 | Sources unchanged, regraded. Each funclet is a `jmp 0x00C3E4C0` produced by its parent's member-class pick-any dtor COMDAT (??1CVtable_012b5868 / ??1CTreeNodeSlot_00c55130 / ??1CAudioRingBuffer). The grader maps each jump by the leaf relocation (pk source `a`). R-NFB19-2 (ICF rule): one self, with binders. The parents' member classes become CSalSwBuffer / the owner classes in step 03, with the ctor 0x00C5D0A0 (DEBT D-NFB20-2). |

## Cut
- **Retail references to 0x00C3E4C0:** the 7 rows above, all in the run. Six are E9 jumps (4 funclets, 2 thunks) and one is an E8 call (0x00C5D0C0).
- **reloc_bindings:** at HEAD and in main, no line has target 00c3e4c0.
- **T3_PORT_QUEUE / UNMATCHED_ROWS:** neither names any of the 8 rows.

## Tables
- TABLE_CHANGES: add `??1CSalSwBuffer@@UAE@XZ 00c3e4c0 00c5d0c0`. One line per (symbol, target); 0x0122AE40 / 0x0122AE50 are the same pair.
  - derive asked for it; the pair is absent at $W and in main.
  - No reloc_bindings line is deleted or respelt.
- **Not added (flag F-NFB20-3):** derive also lists `?g_AutoTinyThunkObject_0143bf88@@3UAutoTinyThunkTarget@@A 0143bf88 0122ae40` and the
  `_68` / 0122ae50 pair.
  - They predate this run: RELSYM_HEAD lists the same UNDEFs.
  - The statics already carry 3 spellings each, and step 03 respells them to the SDK statics (R-NFB2-2).
- HAND_TABLE_CHANGES / CATALOG_CHANGES / T3_PULL: none.

## Gates (evidence/)
- **Grades:** GRADE_{head,new}_{ns,st}.txt, and GRADE_after_{ns,st}.txt (rows at landed paths + after tables): 8/8 RELOCATION_MATCH PASS.
  - New and after: the 00c3e4c0 STANDIN_LEAF is gone.
  - The binders keep the HEAD STANDIN_LEAF warnings on their own selves, and RELOC_NAME on the catalog label until relabel applies.
- **relsym:** 15 problems at HEAD, 13 new.
  - Gone: the stand-in UNDEFs ?Dtor_00c3e4c0 / ?Invoke_00c3e4c0 x2.
  - New: `??_GCCodaObjectBase@@UAEPAXI@Z`, the vftable's ??_G (pick-any, symeq EQ v 0x00C3C840; NOADDR until 0x00C3C840 is respelt).
- **pk:**
  - 00c3e4c0 gains the pick-any ??1CCodaObjectBase (EQ 00c3c830) and ??_GCCodaObjectBase (NOADDR, symeq EQ).
  - Every other row: identical to HEAD. No NEQ.
  - POST_SIM: 0 holds, every leaf-line OK.
- **witness:** control 1/1 table line reproduced (the add). derive after the add: 0 missing function pairs; only the 2 pre-existing static
  pairs above.
- **tracker:** 00c3e4c0 standin -> agree_descriptive. Nothing else moves (EXPECTED_MOVES.tsv).
- **purity:** 8 genuine / genuine. **passchk:** 8 tests unchanged.
- **land_check:**
  - lcrest PASS (OWNCLAIM="PRIORITY nfb6"): holds, results, stale.
  - pre stops at the claim stage.
