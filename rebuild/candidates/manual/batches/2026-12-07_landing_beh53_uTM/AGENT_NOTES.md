# Agent BEH53 (2026-12-07): the behaviour lane after BEH52 (worktree wt_BEH53)

Tools: BEH52's tools/ copied and repointed (agentBEH53 / wt_BEH53 / claim BEH53). New: uprobe.sh (one cl compile, many leaf compares),
fwcalls.sh (FableWin.exe debug function -> its calls in order, ILT thunks resolved, PDB names), mk.fn (one-edit experiment helper).
trk/rec.json built on wt_BEH53's HEAD (headrec.sh, nogit shim). No git was run. Every grade, compile, hdrcheck, pk, vtgate and land_check
waited on $S/LANDING_IN_PROGRESS. land_check ran with the shim stripped from PATH. The includer proof's one DIFF (0x0076CCE0) is the overlay path in a `__FILE__` string only:
with both include paths normalised the preprocessed TUs are identical (same `__LINE__` 58), so it is SAME at landing. The background jobs (hdr.sh PID 397, headrec.sh) were mine
and have ended. None is left running.

## Runs
| run | rows | what | table | T3_PULL | moves |
|---|---:|---|---|---|---|
| uTM | 16 | the thing_manager.obj chain as one Option S unit: 0x005239C0 / 0x005252B0 / 0x00525CD0 / 0x00525D90 move into the owner 0x00523CF0 (real bodies, shared headers) as thin rows; uLU's 0x005271B0 (helper form) and 0x004FEEC0 ride along unchanged; 9 owner includers carry test-only changes | 4 lines (BEH51/52's 3 + SavePersistentState -> RuntimeSaveEntities), 1 HAND rewitness, relabel | nf310, nf306, nf311 (stale), nf420 (stale) | 005239c0 split_fixable, 005252b0 split_unknown, 00525cd0 split_fixable -> agree_pdb; 005271b0 split_unknown -> agree_std |

16 rows (7 code rows, 9 test-only includers). EXPECTED_MOVES_ALL.tsv: 4 moves. uTM supersedes BEH52's held uLU (landing beh52 held_uLU):
0x00525CD0 / 0x00525D90 are now thin rows of the edited owner, so uLU cannot land beside it. Retire uLU.

## Landing order
Settle R53-1..3 (RULINGS_NEEDED.tsv) first. Then land uTM alone, before any other run touches thing_manager.obj or the five headers: pull
the 4 T3_PULL.tsv lines verbatim before pre, and apply the HAND rewitness line. land_scripted writes every row before grading, so the thin rows
compile against the new owner.

## Scope 1: done (uTM)
- Every callee body of the chain has to be visible to VC7.1 in one TU: RuntimeSaveEntities reads the savers, SaveThings reads
  RuntimeSaveEntities, OnLevelsUnload reads SaveThings. Retail has them all in thing_manager.obj (both PDBs' module streams). So the chain
  can only be the owner's unit. A separate unit would duplicate the saver bodies, which is a real LNK2005.
- RuntimeSaveEntities on the headers matched on the first compile (379). OnLevelsUnload / OnLevelUnload match as soon as the real SaveThings
  precedes them; the retail OnLevelsUnload is 179 bytes, not 177.
- SaveThings: with the plain FableWin source shape, VC7.1 expands `toDelete.push_back(pthing)` in place, while retail calls 0x00436C80 at all
  three sites. Measured, not guessed:
  - The two local-vector sites stay out of line because `pthing` already had its address taken by an earlier expanded by-ref call (an
    `IS_THING_ALIVE(pthing)` moved before the push makes the toDelete site out of line too).
  - It is not a caller-size budget: up to 8 extra live calls or 9 dead ASSERT arms change nothing, and the position in the TU, /Os and
    auto_inline make no difference.
  - The fix is in FableWin's debug body: its loop opens with `xor eax,eax ; je body ; jmp after`, the VC6 for-scope macro
    `#define for if (0) {} else for` (GOTCHAS hand3c, precedent 0x007C4430). Spelled `if (false) {} else for (...)`, SaveThings is EQ (312)
    and every other body of the unit stays EQ.
  - FableWin's ASSERT on pthing's map number (thing_manager.cpp line 326) changes no byte either way, so it is left out (no
    FABLE_RETAIL_ASSERT_DEAD_ARM / CTCPhysicsBase in the owner).
- Names from FableWin's debug body (fwcalls.sh), all in the exact PDB spelling: GetClassList (FableWin, one PDB);
  IsDeletedOnOwnerLevelOutOfScope / IsPersistOnUnloadWhenInLimbo (FableWin, one PDB; emitted right after SaveThings); IS_THING_ALIVE
  (FableWin, the landed `_PASS30` template); OnNonKillingLevelUnload (slot 42, BEH51's PrepareForLimbo lead). No made-up name was added.
- Headers outside my named set that I edited (add-only): engine/CQuestManager.h, engine/CClassFactory.h and
  engine/NThingManager_CEntityRuntimePersistence.h. None is in BRIEF_DEF45's set (DEF44's: the def headers, CTCInventory*, CCategory.h,
  stlport/, fable_algorithm.h). stlport/ and fable_algorithm.h are only included, never edited.
- Owner includers: the owner's new bodies add outside callees, so the 9 includer tests (and the owner's) that link the source object would
  LINK_FAIL. Each gains an alternatename block; the four self-contained includer tests are unchanged and PASS.

## Findings / recipe (for GOTCHAS)
- Within one TU, VC7.1 expands an inline `f(const T& x)` at the first site where `&x` is taken and calls it out of line at later sites with
  the same `&x`. The order that decides "first" moves with the CFG shape, so a VC6 `if (0) {} else for` loop can flip which site expands.
  When retail calls an inline STL member out of line in one function and expands it elsewhere in the same TU, read FableWin's loop
  prologue before reaching for a NOINLINE opt-in.
- An Option S owner edit that adds outside callees breaks every includer test that links the source object. Grep the tests for
  alternatename blocks and give each an `=_<never-called stub>` line per new external.
- A table delete of a made-up spelling must check every landed emitter, not just its witness. `??1CMemoryDataOutputStream@@QAE@XZ` is
  witnessed by 0x005239C0 but also referenced by 0x006F92A0 / 0x004FBDE0 / 0x009B08C0 (compiled), so it moves its witness instead.
- T3 lines can go stale under an Option S owner port: nf311 (0x00521EB0) and nf420 (0x00522600) describe row-local models those rows no
  longer have.
- nf311's 0x005239C0 binder clause is stale after uTM (the row calls the PDB UAE dtor). Its other binders still stand.

## Scopes 2-4: not attempted
All of scope 1's context went into the push_back puzzle and the unit's gates. HELD.tsv carries BEH52's analysis of BEH50's eight vftable
leads, the 0x00859A20 FinishAction callers, the older `PRIORITY beh53` lines and the pool, unchanged.
