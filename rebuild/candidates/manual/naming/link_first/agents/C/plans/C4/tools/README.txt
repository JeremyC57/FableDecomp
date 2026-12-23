C4 tools: respell the callers of a landed row, prove it by a trial compile. For C2, C3, C7: same kind of list.
Setup: copy tools/ and env.sh to your folder; replace the C4 path in data.py and in the sys.path lines (`sed -i s#research/C4#research/<ID>#`), set the filter in data.py:entries(); own Wine prefix in env.sh.
  . ./env.sh >/dev/null 2>&1        (with the redirect: Wine otherwise holds the pipe)
Before: git show origin/FullDecomp:rebuild/candidates/manual/COORDINATION_CLAIMS.tsv > tmp/claims_origin.tsv
Order (each call under two minutes, one cl at nice 15, results cached, repeat until "done now 0"):
  types_known.py; decide.py --test; decide.py    which name stands (tmp/decide.tsv); hand-proven names in overrides.tsv
  rttinames.py                                   destructor names against retail's RTTI tables (found one wrong name)
  pusers.py                                      landed callers of a renamed home that the list does not have
  plan.py                                        scripted edit or reason, per use (respell.py is the editor)
  run.py SECONDS                                 trial compile per row; prove.py holds the check; fails.py VERDICT N WIDTH lists refusals
  gates.py --test; gates.py                      header rules of the landing (hdr_gate, local_models): a proven text may still be refused here
  onto.py SECONDS; fold.py                       such rows onto the shared header, opt-in blocks
  finals.py --test; finals.py SECONDS            final texts in final/src with the merged headers, compiled and checked once more
  testfix.py SECONDS                             do the row's tests still find their stand-ins (symbols only)
  thin_sdd.py; classdel.py                       ??_G rows as thin rows of an emitting unit
  twins.py                                       container pairs with equal bytes near each other (A's rule of 2026-12-23)
  write.py                                       hand-back files; stops when the counts do not close
The check (prove.check): 1 both objects equal, section by section, under ONE map old -> new name; 2 the row's own function equals retail; 3 a handed-back name must stand at retail's call target; 4 no name gets worse.
Deliberate faults (finals.py --test): 6 of 6 wrong targets and 12 of 12 changed numbers refused. The first version let a wrong target pass; it is fixed and all rows were run again.
Use: apply kits/<group>/PATCHES.txt to a clean worktree, then respell_batch.py prep / build with that group's KIT.tsv and --hand HAND.tsv.
