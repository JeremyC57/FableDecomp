# Agent B (PLAN5 round 13): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`; round-13 work in `$S/p4b/r13/`. Earlier notes: PAUSE_STATE_round12.md .. _round1.
Round-13 scripts: gate13.sh / dry13.sh / reset13.sh / commit13.sh / dry_check13.sh (worktree wt_p4b13, removed at the pause; recreate it
with `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b13 origin/FullDecomp`). **Owner rule (2026-12-17): agents never commit
or push.** commit13.sh is retired: leave the finished kit in `$S/p4b/kits/<KIT>/` and message the coordinator (path, base, pass line, moves).

## This round: P4B_R13A gated KIT_P4B_R13A_GATES_PASS at fb3fd5a425 (run 2), committed by the coordinator as ef80fc44ec, queued behind P4A_TR1
- Kit `$S/p4b/kits/P4B_R13A` (132 rows, 133 tracker moves): 130 D5 CDefPointer<T> Release / ~ copies (8 one-PDB single-T; 122 multi-T
  placed Release group then ~ group in FableWin module order, recorded in the new rebuild/oracles/placement_guesses.tsv), 0x005B3167
  (0x0042AE90 private bound, OBJEQ), 0x00A609C0 (struct pair + private bound, LEAFEQ). Run 1 stopped only at step 10 (STRONGDEF.txt 416 KB;
  fixed by the coordinator in fb3fd5a425).
- Rulings this round: 0x01229B40 (+0x013BADD8 / 0x0121EF70) belongs to agent C; one-PDB rule covers nf426's single-T rows; multi-T rows
  may land a best-guess placement (placement_guesses.tsv, empty basis, `placement:` evidence) only where the bytes cannot decide (measured:
  all copies in a TU byte-identical, no relocations); boundary / count-mismatch rows stay HOLD; 0x0054E4F0 stays out of lane B (TRUTH).

## Lane files ($S/p4b/r13)
- K.tsv (132 kit lines), HAND.tsv, a.patch (005b3167), edit_a609c0.py, gen13.py (single-T), gen13b.py (plan-driven multi-T),
  plan_mt.py -> mt_plan.tsv (placement plan: address member T symbol TU k n bound own), DALL.tsv (decisions), PG.tsv (placement lines),
  build13.sh (reset, prep, apply, build), cc13.py (HEAD/new compile of one row), objdiff.py (whole-object COMDAT diff), dryaddrs.txt.
- Measurements: aca830.orig + the T3 line in the kit (0x00ACA830 parents-first: 2 macros make the copy IDENTICAL, TU +31 / ~6 COMDATs).

## Exact next steps
1. P4B_R13A (ef80fc44ec) waits in the queue; the coordinator does its T3 strikes / rewords and takes 0x004D9B9F to TRUTH F2d.
2. D5 left: 0x004044D0 / 0x00A9CB30 / 0x00A9CFB0 (one-PDB CIVCountedPointer, needs a header-row form) and lib_mesh_data_bank (10, CCountedPointer
   / CIVCountedPointer names) - T3 lines in R13A. Smaller D5 groups: `?Adopt@CIVCP` 36, `?Assign@AutoTinyCountedHandle` 26, `?Assign@CIVCP` 16,
   CIntelligentPointer 17 + 7: these rows have callers (Adopt is called), so T comes from the callers' member types; not started.
   0x00428CBF now has a unique self (?CIVCountedPointer_Dest_val@...): needs a name or basis.
3. Then C6 by container class, largest unit first (`__uninitialized_copy<>()` 144, `list<>` 129, `_List_base<>` 109, `__copy<>()` 108, ...):
   placeholder element types (CUnprovenRecord*, N<addr>::Element) need the real T from the callers; one shared model per kit (STL2 pattern).
4. 0x006F5C10 truth-fix (STL-R2: 30 includers with FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY; PAUSE_STATE_round8 lines 12-16) and the
   C6 leftovers (round 9/10 notes) are still unstarted.
5. 0x005F9E60 / 0x005F9EA5 `_M_create_node` route: unstarted (T3 P4B_R7FIX2).

## Lessons (measured)
- respell_batch reverts a row whose new TEST gains a local model of a class with a shared header (SHARED_HEADER_AVAILABLE): write tests as
  self-contained models with other class names (DefHandleModel), as EP7 did.
- A self respell off a stand-in whose catalog name is a stand-in lands as `catalog_standin` unless the kit carries ORACLE_EDITS `name` lines.
- Moving one address off a shared stand-in self can move the other sharer (0x00428CBF standin -> agree_unverified): take EXPECTED_MOVES from the dry run.
- A large new-self kit makes 6b's listing big (fixed: strongdef_check writes OUTSIDE_COPIES / SAME_COPIES side files).
- orphan_cache is now warm (13,409 hits): definer checks are minutes, not half an hour.
