# Agent B (PLAN5 round 22): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`. Round-22 work is in `$S/p4b/r22/`:
- a = R22A, b = R22B, c = R22C. Each holds its K / HAND / DECISIONS / compose.py / probe bodies; the out and gate folders are deleted (disk rule).
- `r22/scope22.py` + `r22/scope.tsv`: unit / binder-lane scope of the PILOT_CGROUPS records.
- `r22/syms.py`: dumps the COFF defined / external symbols of an object.
- `r22/b/probe/{probe.sh,chk.py}`: compiles HEAD and probe bodies with catalog flags, then runs leafeq with an auto callee map.
  `r22/c/probe/` holds the proven bodies for 0x004CBED0 / 0x00680750.
Earlier notes: PAUSE_STATE_round21.md .. _round1.
- Scripts gate22.sh / dry22.sh / reset22.sh / dry_check22.sh run on worktree wt_p4b22, which is removed at the pause. To recreate:
  `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b23 origin/FullDecomp`, then sed wt_p4b22 -> wt_p4b23 and 22 -> 23 in the script names.
- Agents never commit or push. Disk rule: after a hand-over, delete that kit's gate, dry and out folders; check `df -h /` before a gate.

## Kits this round (all handed to main)
- **P4B_R22A** (landed 1498524be1): 7 sort_heap self ports (NF87 route). 8 moves.
- **P4B_R22B** (committed 3e2cea7568): 3 CCountedPointer-pair __adjust_heap ports with pair operator= riders. 5 moves. Its FINDINGS
  lines are in FINDINGS_LOG (269d8e24ac).
- **P4B_R22C** (committed e288fbdb6f): 3 scalar __adjust_heap ports. 5 moves.

## Rulings this round
- A kit may be organized per sort TU / element type across the sort_heap / __adjust_heap / __pop_heap / pair<> units. Five or more moves.
- **Next kit: carry 0x004CBED0 and 0x00680750.**
  - List every Codex record they move in EXPECTED_MOVES as riders: 0x00680460 standin -> agree_std, 0x004CFD80 standin -> agree_unverified.
  - Change no Codex source; binding-only TABLE adds are fine. Mark the riders in the README.
- **Open problem for that kit:** gate step 8 also reports that Codex 0x004CB640 *gains a spelling* without a status move (split_unknown
  stays). land_check counts an EXPECTED_MOVES line with no status change as MISSING, so it cannot be listed there. Find out where the third
  spelling comes from (after the kit, look at the census pairs at 0x004CB640: another binder of `?_Push_heap@@YIXPAUSPair...`?), or ask main
  for a ruling (drop 0x004CBED0 again, or let land_check take a gain-only line).
  - Without 0x004CBED0, the kit is 0x00680750 (1) + riders (2) = 3 moves.
  - Add 0x00A5A580 (float, less<float>) and 0x00A20750 (CAStarState*), the cheap __adjust_heap stand-ins at 1 move each, to reach 5.
- **Then CIntelligentPointer<> (36)**, the next large unit. The __pop_heap / pair<> TUs follow.

## LEFT / next
- **sort_heap LEFT:** listed in the R22A README.
- **More __adjust_heap stand-ins:**
  - 0x00A7F0F0 / 0x00A7F1A0: a second binder uses the V-pair spelling, so they stay split.
  - 0x0073D7C0, 0x00B852F0, 0x0086F450: value types.
  - 0x00497160 (CWideString), 0x004C2C70 / 0x004C2D10 (CMeshInfo): not probed.
- **__pop_heap<>() stand-ins** (0x009E7060, 0x00CB6B00, 0x00CBBAD0, 0x00624800, 0x00A462A0) unlock the 5 sort_heap rows that need STLP_HEAP.

## Lessons
- **Probe first:** write a body-only probe with the catalog flags, then check the leafeq map with the right callee pairs. Map by template
  base name and prefer the `??$__` candidate. The R22 probes predicted every build.
- **Pick-any emitted copies:** compare them to the home row's HEAD object (comdat_cmp) before the build.
- **The gate catches what probes don't:**
  - 6b: another landed row holding a differing pick-any copy (0x007A4140);
  - step 5: an unbooked no-home copy reached by the leaf;
  - pk_all: a differing `CCountedPointer::ReleaseData` home;
  - step 8: a gained spelling on another lane's row.
  Drop the row and rebuild.
- **HAND.tsv** needs a header line: `owner old new target`.
- **decisions_check COVERAGE** reads the assign `rows_touched`, which goes stale after a landed kit. Explain it in the README.
- **Compile timeouts:** CMusicManager.h and CRandomAppearanceMorph.h probes took over 500 s; skip those types.
