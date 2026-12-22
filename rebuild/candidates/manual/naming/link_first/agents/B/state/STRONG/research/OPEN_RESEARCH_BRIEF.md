# Brief: second research round (SR13, SR14), the names the first round left open, 2026-12-22
Same task, folder layout, tools, output files and rules as `/opt/fable_lane/STRONG_RESEARCH_BRIEF.md` (read it first; your folder is `$S/sr/<YOU>/`). Differences:
- Your homes are in `OPEN_GROUPS.tsv` (home, groups, callers, who looked at it before, the reason it stayed open); full lines in `ROUTE_ROWS.tsv`. Start from the earlier work, do not repeat it: `$S/sr/SR<n>/` README.md, PROPOSALS.tsv, ROUTES.tsv, RECHECK.tsv,
  `recipes/`, `try/` of the researcher named there. Say in each line what is new.
- Read `$S/sr/SHARED.md` (rulings) and `$S/sr/BUILD_NOTES.md` (what the builders learned since; later lines win). Newest rules: EXTRA_RULES.md, all sections from 2026-12-18 on, the last one (owner: link-breaking work first) included.
- The shared headers have changed: B_STRONG_HDR_1 (128 changed, 26 new headers) has landed. `$S/codex_review/kits/B_STRONG_HDR_1/README.md` has the table "Recipe changes". Several rows were open only for want of a header: check those first.
- **Question 3, new, per home: who else defines this name?** The first round did not ask it, and four full gate runs stopped on it. For the home's present and proposed name, list EVERY landed row whose object defines it (strong or pick-any), not only the callers:
  `$S/sr/WAVE2_SCREEN.tsv` and `WAVE2_SUMMARY.tsv` (builder B6, still growing; a "second pass" on what recipes emit follows) plus your own look with the symbol cache as B6's script reads it. For each definer: selection, comdat_cmp against the home
  (`$T/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py`), and what must happen to it in the same kit (nothing / shared body / declaration only / home to pick-any under rule 3 / leave out).
  Write `DEFINERS.tsv`: home, name, definer, selection, called y/n, verdict, action. Also check with `$S/sr/recheck.py` that your recipe gains no differing copy, and that a differing copy the landed row already has is unchanged or becomes equal.
- Verdict per group in `RESULT.tsv`: group, homes, READY (recipe + all definers handled: list every row to edit) | NEEDS_RULING (the question in one sentence, your recommendation) | WAITS (for which landed kit) | OPEN (what you tried, best residue).
  READY groups are what the owner is waiting for: do the ones nearest to it first; an unmatched function body (DIFFER) gets about 6 new ideas, then OPEN.
- Machine: 4 busy cores, disk nearly full: one light process at a time, `nice -n 15`, under 150 MB of new files, no new worktree, do not take orphan.lock / orphan2.lock / gate.lock.
- Report to main with SendMessage after your first ~6 groups, then at the end. Builders use READY groups from your first report, so its recipes must be final.
