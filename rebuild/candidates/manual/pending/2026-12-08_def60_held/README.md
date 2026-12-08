# DEF60 held runs (2026-12-08): bq409 and invpc wait on account B

Agent DEF60 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF60.md`). Its runs inv, c298 and idle landed
(`batches/2026-12-08_landing_def60_*`). These two runs each touch an account-B address, so they wait for B's agreement in
`docs/journal/2026-11/COORDINATION_LOG.md`. Both passed their gates in the agent's grade (each run's README and evidence/).

## bq409 (9 rows): B's question (a), R60-1
- The answer to B's question (a) is in `B_ANSWERS.md`:
  - 0x00410F30 is `std::vector<char>::vector(size_type)` and 0x00411910 is `CArray<char>::CArray(unsigned int)`. The landed selves and bindings
    have them swapped.
  - Evidence: four identical 77-byte retail bodies (two vector / CArray pairs); FableWin's debug call sites split the 8 callers 2 / 6, the same
    split as retail's calls.
- The run respells both selves and ports the six A callers (0x00507C30, 0x004B6380, 0x00996390, 0x009A8840, 0x009EC890, 0x00B41FA0).
- It also ports **B's landed 0x00409730**: one define, FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE -> FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE. That makes
  its call to 0x00411910 compile as retail's out-of-line `CArray<char>(n)`.
  - Without it, the table swap would bind its leaf call to the wrong constructor.
  - 0x00409730 is B-authored (landing acctB_b12b4), so the coordinator lands bq409 only when B agrees. Otherwise B re-lands the same
    one-line change itself and A lands the other 8 rows.
- reloc_bindings: 3 deletes and 2 adds (bq409/TABLE_CHANGES.tsv). Tracker: 2 moves, split_fixable -> agree_pdb.

## invpc (0x00591E5E ConstructScreenPC): R60-2
- The self becomes the PDB virtual `?ConstructScreenPC@CTCInventory@@UAEPAVCComponent@NUISystem@@PAV23@@Z`, ported onto engine/CTCInventory.h plus
  engine/NUISystem_CManager.h (FABLE_RETAIL_CMANAGER).
- Its port respells the binding of its callee **0x00590F0B, account B's reserved row** (UNMATCHED_ROWS: acctB B12A):
  - delete `?GetItemsListUIComponentPC@CTCInventory@@QAEPAUCComponent@@PAU2@@Z 00590f0b 00591e5e`;
  - add the PDB spelling `?GetItemsListUIComponentPC@CTCInventory@@QAEPAVCComponent@NUISystem@@PAV23@@Z` (Ego_r + FableWin).
  - B's row source is not touched. The tracker moves 0x00590F0B agree_unverified -> agree_pdb.
  - It lands when B agrees: B's row should take the PDB spelling as its self anyway.
- One hand line: the def58_ca held ConstructScreenPC slot line (invpc/HAND_TABLE_CHANGES.tsv).

## Question (b), landed now
`??1CAFile@@UAE@XZ` reaching 0x0099A300 is an identical-code fold onto `~CBaseClassNonCopyable` (B_ANSWERS.md (b), bq409/evidence/fold). The
coordinator added the FOLD_LIST_ADDS.tsv line to `rebuild/oracles/fold_list.tsv` with the def60 landing. It does not depend on either held run.

## Superseded (2026-12-08)
B answered R60-1 and R60-2 "yes". Both runs landed: `batches/2026-12-08_landing_def60_bq409` and `batches/2026-12-08_landing_def60_invpc`.
