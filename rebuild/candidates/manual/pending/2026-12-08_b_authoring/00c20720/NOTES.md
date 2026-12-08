# 00c20720 CSoundEvent::CheckState -- blocked on an owner ruling (run 15, B12B), 13 grades
Lessons that apply (prior notes): VC7.1 folds an all-empty switch to `ret 4` (hand434 LESSONS); libpk 0xC08AE0..~0xC40000 is
LTCG-built (EXTRA_RULES chunk 433), so statements can vanish at link time after the switch is lowered.

## Result
- Key finding: retail's shape is "seven EMPTY cases + a NON-EMPTY default whose body emits no code". Retail's dword table has ONE
  entry (the cases' common target) and the byte table seven zeroes, so at table build the cases shared one label and the default had a
  different one; both became the same `ret 4` only later.
- v/b3.cpp = draft + `default: _ReadWriteBarrier(); break;` (intrinsic, emits nothing) -> RELOCATION_MATCH (fg). It is an INVENTED
  device (nothing evidences a barrier in a libpk state check); not landable under the brief. Recorded, not handed back.
- Barrier in all seven cases (b1) -> 52v43: a 7-entry dword table with no byte index (each case its own label). Barrier after the
  switch (b2) -> folds (3v43).
- Plain default-only bodies that all fold to `ret 4` (3v43): empty inline error call (c1), dead local store (c2), __noop (c3),
  `return;` in default (d1), `return;` in every case (d2), dead double computation (d3), __assume on the parameter (e1), goto a label
  after the switch (e2), static empty function defined later (e3). Earlier runs' all-case probes: see differ/00c20720.cpp line 10+.
- Hypothesis for retail: `default:` calls a cross-module empty assert/trace function (the libpk release ASSERT/trace hook); under
  LTCG the call is deleted after switch lowering. Plain non-LTCG C++ cannot reproduce that (every form inlines/folds first).
- Next experiment (not run: the brief allows grading only through fg.py): ltcg_grade.py with default calling an `extern` empty
  function defined in a second TU (/GL + /LTCG), to confirm the LTCG mechanism; and an owner ruling on whether a no-code intrinsic
  (or an LTCG-graded form) may stand for an LTCG-deleted call.
- EXTRA_RULES "Inferred statements (owner, 2026-11-12)" may cover b3: the bytes prove a default-case statement that emits no code and
  survives switch lowering existed; `_ReadWriteBarrier()` cannot change the result. But it is an MSVC intrinsic (FABLE_PORTABLE twin?)
  and not a wording a programmer would plausibly write there -> owner/coordinator ruling (status stays blocked).
- b3 is an fg-only RELOCATION_MATCH (fg normalises jump targets and this body is mostly a jump table): NOT strict-confirmed with vland.
