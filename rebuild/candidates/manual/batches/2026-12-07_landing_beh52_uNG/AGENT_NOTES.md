# Agent BEH52 (2026-12-07): behaviour lane after BEH51 (worktree wt_BEH52)

Tools: BEH51's tools/ copied and repointed (agentBEH52 / wt_BEH52 / claim BEH52); nogit shim, stubinc, tmpl copied. trk/rec.json built on
wt_BEH52's HEAD (headrec.sh, nogit shim). No git was run. Every grade / compile / hdrcheck / pk / land_check waited on $S/LANDING_IN_PROGRESS
(DEF44 was landing when I started; nothing ran until the lock cleared). Exception: the direct pk_all calls that wrote
uLU's evidence/pk_post_lines.tsv and two same-method pk_all compares of 0x006F5C10 did not poll the lock (PK_post.tsv files came through pkrun.sh, which did). land_check ran with the shim stripped from PATH.

## Runs
| run | rows | what | table | T3_PULL | moves |
|---|---:|---|---|---|---|
| uLU | 5 | BEH51's held uLU re-gated for R51-A: the thunk row 0x005271B0 is now the R48-3 helper form (no include of 0x00525CD0) | 2 replace + 1 delete; relabel | nf310 (0x00525CD0 line) | 005252b0 split_unknown, 00525cd0 split_fixable -> agree_pdb; 005271b0 split_unknown -> agree_std |
| uRS | 2 | the two stand-in `_Retail` selves 0x00907670 / 0x00908DA0: self_symbols.tsv re-key to the PDB selves (their Leaf since HP7) + row-local engine models -> engine/CWorld.h / CMainGameComponent.h | none | - | none (already agree_pdb) |
| uNG | 2 | 0x008C9F40 NymphGetHitDie::FrameUpdate: header port (new add-only `_FRAMEUPDATE`), self QAE -> UAE, callee GetProgress -> GetPercentageComplete; 0x006F5C10 (the prototype TU) defines the new macro so its emitted slot 56 is right (30 includers regraded) | 1 delete | - | 008c9f40 rtti_identified -> agree_pdb |

9 rows. EXPECTED_MOVES_ALL.tsv (allsim over the union): 4 moves, equal to the sum of the runs' own EXPECTED_MOVES.

## Landing order
The three runs share no row, header or table line: any order. Suggested uRS, uNG, then uLU after R52-1. uLU: pull the T3 nf310 line
(T3_PULL.tsv, verbatim against main's T3_PORT_QUEUE.tsv) before pre; 0x00525D90 includes 0x00525CD0's row, so land those together (land_scripted
writes all rows before grading). After uRS lands, the two derived slot lines landing beh51 skipped (DERIVED_skipped_conflict.txt) can be re-derived:
slotscreen on them reads 2 ok (simulated).

## Headers
- uLU: engine/CThingManager.h (BEH51's `_LEVELSUNLOAD`, unchanged; R51-B).
- uNG: engine/CCreatureAction_NymphGetHitDie.h, new add-only `FABLE_RETAIL_CCREATUREACTION_NYMPHGETHITDIE_FRAMEUPDATE` (declaration only).
  Not in BRIEF_DEF44's or BRIEF_DEF45's set (DEF45: DEF44's set, CWorld.h and CThingManager.h stay BEH); same lane precedent as BEH50's `_FINISHACTION`
  opt-in in the same header.
- uRS: no header change (uses engine/CWorld.h, CMainGameComponent.h as they are).
Base check (after DEF44 landed, lock clear): every run row's orig/ and worktree file equal main; every header the runs include or change equal main;
the three uLU table lines and the nf310 line present in main as the runs expect.

## Scope 1: R51-A answered
- The vcall thunk does not need 0x00525CD0's source. A TU that only takes `&CThing::OnLevelUnload` (unnamed-namespace helper, internal) under
  0x00525CD0's headers and macros emits `??_9@$BKM@AE` = retail 0x005271B0 (8 bytes). Graded MATCH + PASS (strict headers + strict leaf); pk EQ 0 /
  NEQ 0 / NOADDR 1 (the helper). 0x0043E420 included its owner because it was written as an Option S thin row (one retail .obj slice = one TU,
  GOTCHAS 528), not because the thunk bytes need the owner's code.
- So uLU lands with no newly NEQ object: the stand-in sits only in 0x00525CD0 and 0x00525D90, both NEQ at HEAD (R42-2 shape; DEBT.tsv, 2 lines).
- F39-1: pk reads the stand-in as `strong` (COMDAT NODUPLICATES), the same as 0x005252B0's own self, and after uLU they share the PDB spelling.
  Measured with VC7.1 link.exe: post objects 0x005252B0 + 0x00525CD0 (or + 0x00525D90) give LNK2005; the HEAD objects link clean; a pick-any
  (`inline`) stand-in also gives LNK2005, in both orders. RULINGS_NEEDED R52-1.
- The chain (0x005239C0 -> 0x005252B0) was inventoried, not attempted (HELD.tsv): 0x005239C0 has ~10 row-local models. Lead: the real bodies of
  its two saver callees already live on the shared headers in the Option S owner 0x00523CF0, so the port target is that unit.

## land_check
The stock land_check pre (shim stripped) stops at exactly `holds: no claim line starts with 'BEH52'` (the coordinator adds the claim line), and
it would also hold on T3 nf310 until the T3_PULL.tsv line is pulled. The no-claim copy (tools/land_check_noclaim.py, T3PORT=00525cd0:nf310) is
a diagnostic only, to show the later stages pass; the run does not depend on it.

## Scope 3 (BEH50's leads)
Only 0x008C9F40 is done (uNG): its body stores no vftable, and the sibling 0x008C9FC0's prelude carried it, strict, first attempt. The other eight
store a vftable (inlined copy ctor in the Clones, the ??_G R48-3 form, the ctors), so each needs its class's full slot model to pass vtgate2; HELD.tsv
names what each needs. The 0x00859A20 FinishAction callers (scope 4) were surveyed by source regex only (HELD.tsv), not started.

## Findings / recipe
- A member pointer to a virtual is a pick-any `??_9@$B<off>@AE` COMDAT in any TU that takes it; a thin thunk row can be the R48-3 helper form
  (`namespace { PMF Take() { return &C::Virt; } }`) instead of an owner include, which keeps the owner's stand-ins out of the thunk's object.
- linkt.sh (real VC7.1 link of a handful of objects) is the quick way to answer F39-1 questions: pk's `strong` column is COMDAT selection 1.
- A self that is right in the row's Leaf can still be wrong in rebuild/oracles/self_symbols.tsv (GOTCHAS: it lags landings); slotscreen.py reads
  that file, so a stale `_Retail` self there blocks derived slot lines. A run with only SELF_SYMBOLS.tsv lines fixes it (apply_records).
- engine/CTCPhysicsBase.h's slot 30 is SetPosition(const C3DVector&); rows that call `[reg+78h]` on a physics component under a made-up name can
  take the header form.
- vtdump.py and the other BEH tools need A and W exported (not just set) when run outside env.sh.
