# Agent B (PLAN4 round 12, final agent of the session): state at the pause (2026-12-17)
S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane `$S/p4b/`. Round-12 work: `$S/p4b/r7fix12/`.
Earlier notes: PAUSE_STATE_round11.md .. _round1. Worktree `$S/wt_p4b12` removed at the pause. Round-12 scripts: gate12.sh / dry12.sh /
reset12.sh / commit12.sh / dry_check12.sh (they use wt_p4b12: copy them with the name changed for the next worktree).

## This round: P4B_R7FIX2 committed 85b11c3953 (origin FullDecomp), gated KIT_P4B_R7FIX2_GATES_PASS at d1ba59b072 (run 2), reported
- Kit: `$S/p4b/kits/P4B_R7FIX2` (committed path `rebuild/candidates/manual/pending/2026-12-15_plan3/P4B_R7FIX2/`).
- 19 rows: 14 in-place `_Link_type` respells (OBJEQ) + 5 ports (LEAFEQ): STL3 widened 0x00813530 / 0x006F2760 / 0x006F27B0, STL4
  0x0059B5D7 / 0x00A617E0. 10 tracker moves (dry run = EXPECTED_MOVES, gain_spelling 0). T3_ADD 6 lines.
- Gate run 1 (d1ba59b072) stopped at 6b on 0x00AD6740 (new self = referenced pick-any copy in landed 0x00ACA830, DIFFERENT) -> dropped by
  hand from the built kit (census cache was mid-refresh, prep could not rerun). Run 2 = the trimmed kit.
- During run 2 the coordinator's census refresh (final.sh, ~29k rows, ~5 h from 02:38) had removed ~8,300 cache entries; strongdef
  (6b) treats uncached rows as candidates and compiles them, so 6b took 6336 s (gate total 6684 s). Coordinator: kit held until the census finishes.

## Lane files ($S/p4b/r7fix12)
- edits_v3.patch = the 20-row source state (incl. 0x00AD6740); edits.patch = 19 rows. HAND.tsv / R7FIX2.tsv (19 rows), *_v2/_v3 backups.
- verdicts.tsv (local OBJEQ), verdicts_port.tsv (ports LEAFEQ), port_pairs.py, manpair.py, cc12.py (HEAD+new compile at row path, gate
  flag reading), tiptable.py (coupled-target table), build12.sh (reset, prep, apply, build; NEEDS a complete census cache), T3_ADD.tsv.
- 005b3167.patch: the QBE -> ABE access respell at 0x0042AE90, OBJEQ in the lane; not kitted (HEAD source had no census entry).
- rb/respell_batch_b.py: lane copy (import path, _flagstrip as the gate, binder leafeq with 1-2 callee pairs).

## Exact next steps
1. P4B_R7FIX2 (85b11c3953) waits in the coordinator queue (held until the census refresh ends). Strike-list in its README "T3 lines" and in the report.
2. After the census refresh finishes (`tail $S/census/logs/wdelta-0.log`): 0x005B3167 access respell (apply 005b3167.patch on a fresh
   worktree, respell_batch prep/build with a one-line HAND, OBJEQ expected; 0x0042AE90 then has one spelling) - fold into the next kit.
3. Parents-first follow-ons from T3_ADD: 0x00ACA830's operator[] copy identical first, then 0x00AD6740 (0x00AD24F0 / 0x00AD5630 close
   with it); 0x00A609C0's model to struct pair + private bound (one OBJEQ row); 0x005F9E60 / 0x005F9EA5 need a `_M_create_node` route.
4. Pair thunks: 0x0122AD00 / 0x0122AD20 NEQ (CDynamicObjectHeap dtor inline in retail); 0x01229B40 needs a ruling (datum is the `_$S2`
   temporary bound by the reference static NFire::OPINION_SOURCE_DEF_NAME). Coordinator: keep on T3, rule later. Options:
   (a) EP7 anonymous route: Option S thin row of 0x0121EF70 (Leaf `_$E3`), no DATUM_WITNESSES line, stand-in datum line deleted;
   (b) the same plus a `_$S2` reloc_bindings line at 0x013BADD8 witnessed by 0x0121EF70; (c) the same plus a descriptive datum name.
5. Then (unstarted this round): 0x006F5C10 truth-fix kit (STL-R2), then the C6 leftovers (C6-R2), both as in PAUSE_STATE_round10/11.
6. K6O rows (0x0047547D 0x004754C6 0x00475D07 0x00475D50 + binders 0x00475453 0x00475CDD 0x00519230): their `_Link_type` respell is
   OBJEQ in the lane (edits_v2.patch has the texts) but waits on N1_K6O (one name at two addresses, gate 3c).

## Lessons (measured)
- respell_batch prep needs the census cache complete; during a coordinator census refresh it LEFTs rows and strongdef 6b gets slow.
- An STL4 port whose new self is the STLport operator[] spelling must be checked against landed caller units' pick-any copies first
  (6b): 0x00AD6740 v 0x00ACA830 joined 0x00AD6420 / 0x00BD9110.
- The K6O stand-in selves share one spelling at two addresses: never respell one pair member alone.
