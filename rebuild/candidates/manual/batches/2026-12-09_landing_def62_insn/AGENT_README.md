# Run insn (DEF62, def62 / RN62-1): the libpk worker-queue vector element types

The coordinator accepted RN62-1 (2026-12-09) under the owner's best-guess rule (2026-11-25), then approved the element names.
The run respells the two libpk Dinkumware `vector<T*>` chains from their placeholders onto the landed descriptive libpk names. These
are new names in retail's own style, listed in DESCRIPTIVE_NAMES.tsv: they are not proven.

| chain | `_Insert_n` / fill | element | push side (landed) | pop side (landed) | queue ctor |
|---|---|---|---|---|---|
| One | 0x00C14080 / 0x00C13A80 | `PKCStreamRequest*` | 0x00C26EC0 PostRequest -> 0x00C27130 `Push(PKCStreamRequest*)` | PKCStreamWorkerThread::ProcessNextRequest 0x00C26F80, `vector<PKCStreamRequest*>::erase` 0x00C27020 | 0x00C27070: vector +0x18 -> thread (vtable 0x012B4024) +0x1c |
| Two | 0x00C14270 / 0x00C13AA0 | `PKCRequest*` | 0x00C26A60 PostRequest -> 0x00C26CD0 `Push(PKCRequest*)` | PKCWorkerThread::ProcessNextRequest 0x00C26B20, `vector<PKCRequest*>::erase` 0x00C26BC0 | 0x00C26C10: vector +0x18 -> thread (vtable 0x012B4010) +0x1c |

The `_00c14560`-suffixed destructor 0x00C14560 is on chain One and 0x00C14630 on chain Two, which follows from their `_Insert_n` calls.
No PDB, RTTI or string names either element. The libpk strings are only PKCMailbox.h / PKCStaticQueue.h / PKCOneShotQueue.h /
PKCThreadManager.cpp.

## Rows (8)
- **Self respelt (4):**
  - 0x00C13A80 `?fill_ENavigatorType@@YIXPAW4ENavigatorType@@00@Z` -> `??$fill@PAUPKCStreamRequest@@@std@@YIXPAPAUPKCStreamRequest@@0ABQAU1@@Z`
  - 0x00C13AA0 `?fill_ENavigatorType@@YIXPAH0PBH@Z` -> `??$fill@PAUPKCRequest@@@std@@YIXPAPAUPKCRequest@@0ABQAU1@@Z`
  - The fills are now the `namespace std` `__fastcall fill<T>` template of the `_Insert_n` TUs, explicitly instantiated. Both grade MATCH, as at HEAD.
  - 0x00C14080 / 0x00C14270 `_Insert_n` over `CUnprovenQueueRequestOne/Two` (class, PAV) -> `PKCStreamRequest` / `PKCRequest` (struct, PAU, as the landed callers mangle them). RELOCATION_MATCH.
- **Binder only (4):**
  - 0x00C14560 / 0x00C14630: the local element `PKCRequest_00c14560/30` becomes the chain's element name.
  - 0x00C27130 / 0x00C26CD0: the local `CRetailVectorVC6<T>` (`insert(P, n, x)`) becomes `std::vector<T, std::allocator<T> >` with the out-of-line `_Insert_n`. The made-up element base `CMailboxMessageBase_<addr>` becomes the chain's element name, keeping its member.
  - In all four, the self, the derived parameter type and the bytes are unchanged (FLAGS F62-6).
- **Tests:** 0x00C14080 / 0x00C14270 get the same token respell in their self-contained model; the Pass strings equal the catalog PassPattern. The other six tests are unchanged.

## Grades (evidence/GRADE_*)
- HEAD = new, row for row. Non-strict: 2 MATCH, 6 RELOCATION_MATCH, all tests PASS.
- Strict: the same 4 MATCH / RELOCATION_MATCH. The 4 LEAF_MISMATCH rows (0x00C14560 / 0x00C14630 / 0x00C27130 / 0x00C26CD0, whose catalog leaves are partial) are identical to HEAD.

## Tables
- **TABLE_CHANGES: 14 deletes + 12 adds (see Resend 1).** Every reloc_bindings line that binds 0x00C14080 / 0x00C14270 or their helpers from these rows is respelt; none of the adds exists yet:
  - lines 9737 / 9740: `_Insert_n` from 0x00C14560 / 0x00C14630
  - 17416-17420 / 17421-17425: copy_backward, fill, _Ucopy, _Ufill and _Xlen from 0x00C14080 / 0x00C14270
  - 18706 / 18707: `CRetailVectorVC6<...>::insert` from 0x00C26CD0 / 0x00C27130, now `std::vector<...>::_Insert_n`
- **SELF_SYMBOLS / RESULTS:** 8 lines. 4 are respelt (old = the HEAD payload leaf); 4 are unchanged with full selves.
- **relabel.tsv:** `std::fill` (x2) and `std::vector<PKCStreamRequest *, ...>::_Insert_n` / `std::vector<PKCRequest *, ...>::_Insert_n`.
- **DESCRIPTIVE_NAMES.tsv:** 4 lines (the four respelt selves), basis "style: libpk element inferred from callers / layout".
- **EXPECTED_MOVES:** 0x00C13A80 / 0x00C13AA0 / 0x00C14080 / 0x00C14270 split_unknown -> agree_descriptive (see Resend 2).
- **Empty:** T3_PULL (no T3 line names these addresses), HAND_TABLE_CHANGES, CATALOG_CHANGES.

## Resend (2026-12-09), after the failed landing at d8ec75b989 (main_feedback/)
1. **Lander dup add.** TABLE_CHANGES now has 14 deletes and 12 adds. The second `_Insert_n` adds (witnesses 0x00C26CD0 / 0x00C27130)
   were dropped: their (symbol, target) pairs are added once, with witnesses 0x00C14630 / 0x00C14560. Lines 18706 / 18707 are still deleted.
2. **Tracker.** The simulation was re-run against the main checkout (read-only symlink sandbox, tools/trkrunm.sh; its "before" is main as it
   stands, with bind668 landed).
   - With the 4 DESCRIPTIVE_NAMES lines, the four moves are split_unknown -> **agree_descriptive** (evidence/TRACKER_main_with_descriptive.txt).
   - Without those lines they are agree_std (evidence/TRACKER_main_without_descriptive.txt).
   - EXPECTED_MOVES now says agree_descriptive. The run's lines are descriptive names, so that is the right state.
   - The failed landing saw 0 moves. That is probably because the lander step failed and its tables were not applied when the tracker ran;
     in both simulations the bindings and selves move the four addresses.
3. **pk --leaf R524-1 (copy_backward NEQ, 37 v 33).** The `_Insert_n` TUs now use the Dinkumware two-parameter `copy_backward<_BidIt1, _BidIt2>`.
   - Its tag-dispatched `_Copy_backward` returns the memmove result directly, the body of the landed 0x00C13D40 / 0x00C13D70 rows.
   - That replaces the row-local one-parameter template, in the rows and in their self-contained tests.
   - The gained copies `??$copy_backward@PAPAUPKCStreamRequest@@PAPAU1@@std@@YIPAPAUPKCStreamRequest@@PAPAU1@00@Z` (-> 0x00C13D40) and
     `??$copy_backward@PAPAUPKCRequest@@PAPAU1@@std@@YIPAPAUPKCRequest@@PAPAU1@00@Z` (-> 0x00C13D70) are now **EQ, 33 v 33**.
   - This was checked with pk_all against the main bindings plus this run's tables (evidence/pk_after_main_<addr>.tsv). 0x00C14080 / 0x00C14270
     go from 3 EQ / 1 NEQ / 7 NOADDR to 4 EQ / 0 NEQ / 8 NOADDR. Every other row has no EQ / NEQ change.
   - Row bytes are unchanged: RELOCATION_MATCH, as before.
   - The TABLE_CHANGES copy_backward adds use these spellings (none is in main's reloc_bindings yet).
   - The selves of 0x00C13D40 / 0x00C13D70 (`copy_backward<unsigned long*, unsigned long*>` / `<long*, long*>`) are not respelt here (F62-5).

## Gates
| gate | result |
|---|---|
| pk_all | 0x00C14080 / 0x00C14270: 3 EQ / 1 NEQ / 7 NOADDR (HEAD) -> 4 EQ / 0 NEQ / 8 NOADDR (new); the other rows are unchanged. The GAINED NOADDR lines are renamed inline helpers (they may land under R524-1) |
| relsym | 2 problems: the declared-only `_Xlen` of each chain, UNDEF until this run's TABLE_CHANGES adds are applied (the old spelling was bound) |
| purity / ppcheck / vtgate2 | genuine x8 / 16 same / GATE2 OK |
| witness | 19/19 reproduced. 16 same_witness other_spelling pairs, all pre-existing: the eight helper selves (F62-5) and the PKCCriticalSection / PKCThread suffix spellings of the two destructors (F62-6). No adds proposed |
| land_check pre | screen OK; it stops at the DEF62 claim. lcrest PASS |
