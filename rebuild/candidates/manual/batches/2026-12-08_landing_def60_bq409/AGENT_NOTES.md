# DEF60 notes (2026-12-08). FABLE_ROOT = w23/wt_T1B2; main checkout identical for every row touched

## Count
- **Rows across 5 runs: 18.** 10 self respells (2 of them the EH funclets of 0x00C28E50), 7 caller reworks (bq409, including B's 0x00409730), 1 shared-header port (idle).
  - bq409: 9.
  - inv: 3.
  - invpc: 1.
  - c298: 4 (2 + 0x00C28E50's funclets 0x01213470 / 0x01213479).
  - idle: 1.
- **Self respells: 10.**
  - bq409: 0x00410F30, 0x00411910.
  - inv: 0x00582944 (name-only), 0x005907A6, 0x00591E8C.
  - invpc: 0x00591E5E.
  - c298: 0x00C28E50, 0x00C28FC0, and the funclets 0x01213470 / 0x01213479 (they follow the parent).
  - idle: none; same self, shared-header port.
- **Strict HEADER_POLICY cleared on 4 rows:** 0x00591E8C, 0x00591E5E, 0x00C28E50, 0x004E1566. Also 0x005907A6's strict LEAF_MISMATCH.
- **Tracker moves: 9.** bq409 2, inv 3, invpc 2, c298 2 (runs/EXPECTED_MOVES_ALL.tsv).
- **Held:**
  - invpc (ruling R60-2).
  - def58 scope 5, not reached (HELD.tsv).
- **Header changes: none.** Every opt-in used already exists.
  - bq409:
    - `FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE`;
    - `FABLE_RETAIL_STLP_FILL_CHAR`;
    - `FABLE_RETAIL_STLP_VECTOR_SIZECTOR_VISIBLE_NOINLINE`.
  - inv:
    - `FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22` set;
    - `FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE`;
    - `FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE` / `_PDEF` / `_GETPDEF_INLINE`;
    - `FABLE_RETAIL_CRIGHTHANDEDSET` / `_ROTATE` / `_GETRIGHT_OUTOFLINE`;
    - `FABLE_RETAIL_CINVENTORYDEF_FULL`;
    - `FABLE_RETAIL_CMAINGAMECOMPONENT`.
  - invpc: `FABLE_RETAIL_CMANAGER`.
  - c298: `FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE` (libpk is read only, not changed).
  - idle: `FABLE_RETAIL_CTCBASE`, `FABLE_RETAIL_DEF_CLASS_BASE`.

## Landing order
1. bq409. It must include B's 0x00409730 in the same batch (R60-1).
2. inv.
3. c298. Apply CATALOG_CHANGES.tsv: 0x00C28E50 and its funclets 0x01213470 / 0x01213479 take `/EHsc /Gr /MD` + Compiler rtm-vs2003;
   0x00C28FC0 takes `/EHsc /Gr` and Module std.
4. idle.
5. invpc, only after R60-2.

The runs are independent of each other; no run edits a file another run edits.

## reloc_bindings changes (all runs)
| run | action | symbol | target | witness |
|---|---|---|---|---|
| bq409 | delete | `??0?$CArray@D@@QAE@I@Z` | 00410f30 | 00507c30 |
| bq409 | delete | `??0?$vector@DV?$allocator@D@std@@@std@@QAE@I@Z` | 00411910 | 009ec890 |
| bq409 | delete | `??0CByteArray@N_00411910@@QAE@K@Z` | 00411910 | 004b6380 |
| bq409 | add | `??0?$vector@DV?$allocator@D@std@@@std@@QAE@I@Z` | 00410f30 | 004a0d90 |
| bq409 | add | `??0?$CArray@D@@QAE@I@Z` | 00411910 | 009ec890 |
| inv | delete | `?GlobalUpdate@CTCInventoryBase@NInventory@@QAEX_N@Z` | 005bdd39 | 00591e8c |
| inv (HAND) | add | `?OnCreate@CTCInventory@@UAEXXZ` | 00582944 | 00590d32 |
| inv (HAND) | add | `?ConstructScreen@CTCInventory@@UAEPAVCComponent@NUISystem@@PAV23@@Z` | 005907a6 | 00590d32 |
| inv (HAND) | add | `?GlobalUpdate@CTCInventory@@UAEX_N@Z` | 00591e8c | 00590d32 |
| invpc | delete | `?GetItemsListUIComponentPC@CTCInventory@@QAEPAUCComponent@@PAU2@@Z` | 00590f0b | 00591e5e |
| invpc | add | `?GetItemsListUIComponentPC@CTCInventory@@QAEPAVCComponent@NUISystem@@PAV23@@Z` | 00590f0b | 00591e5e |
| invpc (HAND) | add | `?ConstructScreenPC@CTCInventory@@UAEPAVCComponent@NUISystem@@PAV23@@Z` | 00591e5e | 00590d32 |
| idle (HAND) | add | `?GetInterfaceType@CTCIdleScheduler@@UBE?AW4ETCInterfaceType@@XZ` | 004e1566 | 004e1537 |

- The HAND lines are the held derived slot lines from def58_ca (witness 00590d32) and def59_cb (witness 004e1537). Each line's witness is outside its run.
- def57_tc's duplicate OnCreate held line (witness 00589c55) is not repeated: one line per (symbol, target).
- c298 changes nothing in the table: both new selves are the spellings already bound with witness 00c295b0.
- No line is respelt in place. The respells are a delete plus an add, listed above.

## Answers to account B (B_ANSWERS.md)
- **(a)** 0x00410F30 = `vector<char>(size_type)` and 0x00411910 = `CArray<char>(unsigned)`. The two selves and both bindings were swapped. Retail has no 19-byte wrapper.
- **(b)** `~CAFile` reaching 0x0099A300 is an ICF fold onto `~CBaseClassNonCopyable`. The line is in FOLD_LIST_ADDS.tsv.

## Tool kit changes (tools/, local to $A)
- **cc.sh / cb.sh:** compile one source and make a reloc-masked compare against retail.
- **mkrun_payload.py:** reads `// Toolset: rtm-vs2003|qfe4035` into the payload's `compiler`.
- **grade_run2.sh:** `CLGINC` sets the clang include root; `SKIPCLANG` skips the clang gate, for c298, where the landed twin fails clang the same way.
