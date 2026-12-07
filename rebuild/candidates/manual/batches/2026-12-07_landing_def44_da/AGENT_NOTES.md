# Agent DEF44 (2026-12-07): the def lane after DEF43 (worktree wt_DEF44)

## Status
Five runs in `runs/`, land_scripted format, **9 rows**, all strict headers + strict leaf, RELOCATION_MATCH / MATCH with the test PASS.
Stock `land_check pre` on each stops only at the coordinator's DEF44 claim line; `lcrest` (the rest of pre) PASS on all five. da is also
held by its two T3 nf303 lines; with REL=nf303 (the re-key simulation) its lcrest PASS. No header changed in any run.

| run | rows | what | state |
|---|---|---|---|
| da | 4 | 0x005C2A8E __destroy_aux<CCategory*>, 0x005C2C1F ~vector<CCategory>, 0x0057A233 ConstructScreen (slot 77), 0x005C00A0 ~CTCInventoryBase (full port, vftable vtmi OK) | READY with the nf303 re-key (R44-1) + 1 HAND rewitness |
| vb | 2 | 0x005C0932 _Vector_base<CItem>(n, a) (global-CItem self respelt), 0x005C140E the vector<CItem> copy constructor | READY |
| vr | 1 | 0x005C2013 vector<CItem>::reserve | READY |
| vc | 1 | 0x005C1474 __copy_ptrs<const CItem*, CItem*> (name settled from template structure) | READY |
| cf | 1 | 0x005BFB01 ConfiscateItems: full header port of a narrow row | READY, after vr |

## Landing order
1. **da**: replace the two T3 lines of `runs/da/T3_REKEY_OLD.tsv` (repo lines 709 and 851, each present once, by content) with
   `T3_REKEY_NEW.tsv` (R44-1), then pre; TABLE_CHANGES (2 deletes); HAND_TABLE_CHANGES (rewitness AutoTinyFinishRead 005c2c1f -> 005c2c42);
   relabel (no header line); the two new tests in `runs/da/tests/`.
2. **vb** (independent of da).
3. **vr** (independent), then **cf** after vr (cf's reserve call binds vr's new self; cf deletes the last ?reserve@CItemVector@@ binder).
4. **vc** (independent; new test in `runs/vc/tests/`).

## Moves
`runs/EXPECTED_MOVES_ALL.tsv`: 11 net moves; `trkrun all2 da vb vr vc cf` gives exactly these (`runs/TRACKER_MOVES_ALL.txt`). Per run: da 3,
vb 3, vr 3 (0x005C2013 to split_fixable), cf 1 after vr (0x005C2013 split_fixable to agree_pdb), vc 2. agree_pdb +4 (0x0057A233, 0x005C1E30,
0x005C2C1F, 0x005C2013), agree_std +6, split_fixable net 0 (0x005C140E enters: the CCategory copy constructor 0x005C2086 still binds a made-up name,
NAME_FIXES; 0x005C1E30 leaves). 0x005C2A8E has no move (its made-up AutoTinyFinishRead binder stays, rewitnessed).

## Recipe / findings
- **~CTCInventoryBase (0x005C00A0)** is the 0x005BFB96 Copy macro set plus `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY`, with
  `template<> vector<CItem>::~vector();` and `template<> vector<CCategory>::~vector();`. It matched on the first compile. Use the complete-method
  block (PASS22), not `FABLE_RETAIL_CTCINVENTORYBASE_PASS22_DTOR`, which belongs to the non-complete branch. The TU emits the 86-slot base
  vftable. vtmi passed once 0x0057A233's self was the FableWin ConstructScreen spelling; before that slot 77 was the only BAD.
- **The ~vector<CCategory> chain** is the ~vector<CItem> recipe (0x005C1E30 / 0x005C18C6) with CCategory. One difference: CCategory's
  implicit destructor is called directly (`call ??1CCategory`, no `push 0 ; call ??_G`). Declare `template<> vector<CItem>::~vector();` in the
  __destroy_aux row. Otherwise the instantiated ~CCategory copy drags NEQ copies of ~vector<CItem>, __destroy_aux<CItem*> and ??_GCItem
  into the object (the F43-1 set).
- **reserve needs no header change.** The body is already in fable_containers.h under `FABLE_RETAIL_STLP_VECTOR_RESERVE` +
  `_RESERVE_ALLOCATE_AND_COPY` (DEF43's "no body" referred to the FABLE_RETAIL_STLP_VECTOR declaration). With `_ALLOCATE_COPY_DECL`,
  `_CLEAR_DECL` and `template<> CItem* allocator<CItem>::allocate(size_t, const void*);` it matched first time.
- **Out-of-line allocate:** an explicit-specialization declaration of `allocator<NInventory::CItem>::allocate` gives retail's call to
  0x005C0436 on the proxy. It binds the spelling the table already holds (witness 005c276c).
- **0x005C1474 is `__copy_ptrs`.** `__copy_ptrs(..., __false_type)` and `__copy_aux(..., __false_type)` compile to the same bytes. The
  header's pointer copy() and the 0x005C1F42 TU (the only CItem __copy caller) produce __copy_ptrs, and the landed siblings use it too. It is
  a plain std:: spelling, so no DESCRIPTIVE_NAMES line. Retail never calls or points at 0x005C1474 (an unreferenced COMDAT).
- **Tests:** a HEAD test that calls the old made-up free function by name (0x005C2A8E's `_Destroy_range`) LINK_FAILs once the row is
  respelt. Write a self-contained test and keep the pass pattern (runs/da/tests, runs/vc/tests).
- **Table adds:** 0x005C10F7's landed leaf has no self_symbols line and no table line, so a caller binding it fails relsym (UNDEF). vr adds
  the table line, the same pattern as DEF43 ca's push_back add.
- F44-1 (FLAGS): ports onto CThing.h with GETTC_EXPANDED emit a pick-any HasTC copy that the table maps to a 58-byte function (NEQ).

## Header-set check
No header was edited, so BRIEF_BEH51's set was not touched. Read-only uses: engine/NInventory_CTCInventoryBase.h, CCategory.h,
CCountedPointer.h, CDefPointer.h, CTCBase.h, CTCInventoryItem.h and stlport/fable_containers.h; also CThing.h, CVectorMap.h and
CDefinitionManager.h in the held 0x005BF77D probes only. No hdrcheck2 or includer compare was needed. ppcheck is same on every row and test,
against both the worktree's and the repo's rebuild/include.

## Narrow ports
cf replaces 0x005BFB01's narrow model (R37-2) with the full shared-header port; the narrow row already passed strict at HEAD. Every other row
here is a full port or a respell. HEAD failed strict on 8 of the 9 (LEAF_MISMATCH on the stand-in selves; HEADER_POLICY on 0x005C2A8E and
0x005C00A0); only 0x005BFB01 passed strict at HEAD. No new row fails strict headers in any new way.

## Census (R41-1)
- **da** (evidence/CENSUS.txt): 571 rows, 0 CLFAIL.
  - No landed object defines a ~vector<CCategory> or FableWin ConstructScreen copy, so the two new spellings remap nothing.
  - __destroy_aux<CCategory*> and ~CCategory were already table-bound. 0x00621A20's NEQ copies are the listed F42-1 debt, unchanged.
  - 0x005BFF07 defines a ~CTCInventoryBase copy and a ??_G copy; neither spelling changes.
- **vb / vr / vc / cf** (CENSUS.txt): 632 rows, 0 CLFAIL.
  - No landed object defines the new _Vector_base<CItem>(n, a), copy constructor, reserve or YI __copy_ptrs spellings.
  - __uninitialized_copy / __copy carriers (0x005C1F42) were already table-bound and are unchanged.
- **pk_all new v HEAD:** 0 NEQ in every new object, so no R42-2 case.
- **Deletes and rewitness:** every deleted binder is referenced by no other landed object (census U columns; source grep for
  CRetailVector20 / CAllocProxy20 / CForwarder_005c1474). The three deletes census 2 did not list (`?push_back@CItemVector@@`,
  `?_M_clear@CRetailVector20@@`, `?allocate@CAllocProxy20@@`) were then checked with llvm-nm on the 6 rows naming those types: 0 hits.
  AutoTinyFinishRead is still referenced by 0x005C2C42, hence the HAND rewitness.

## Scope not done (HELD.tsv)
- **0x005BF77D:** two honest attempts DIFFER (evidence in held/005bf77d/). With it, nf303 line 851 (after R44-1) and nf307 retire.
- **Not attempted (context):** 0x005C2C42, 0x005CD2FE and 0x005C2D16 (NAME_FIXES), 0x005BF97D / 0x00898840 / 0x00895A10 / 0x005C2831,
  0x005F3DC6, F42-1 / F42-2, scope 4.

## Process disclosures
- **git:** none. The no-op shim (`shim/git`) was on PATH only inside trkrun.sh (naming_status). land_check / lcrest ran without it.
- **Writes:** only under $A. Probe compiles used absolute paths under $A/x.
- **LANDING_IN_PROGRESS polling:**
  - Polled (wait loop): every grade (grade_run2.sh), cl1 compile, gates.sh, mkrun.sh, census2 (per row), lcall / lcrel, trkrun, and the
    vtmi run on the da object.
  - Not polled: the first four probe compiles' pk_all steps (d1, c1, c2) and the first direct vtmi call on d1. try.sh / vt.sh lacked the
    loop until the advisor pointed it out; added after those.
  - Not polled, read-only: clang -E (ppcheck), llvm-nm / objdump, relsym_t / witness, mkafter.
- **Processes:** no pkill. Every background job (grades, two censuses, trackers, land_check) was waited on to completion; none are running.
- **T3:** the two nf303 lines are given by content. Each is present exactly once in the repo's T3_PORT_QUEUE.tsv (grep -cxF). No new line
  writes a 0x address except its key.
