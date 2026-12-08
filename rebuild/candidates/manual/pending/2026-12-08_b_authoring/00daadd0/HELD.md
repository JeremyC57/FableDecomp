# 0x00DAADD0 CQ_NewOakValeIntroScript::Init -- HELD (B12A run 17): inline-path mismatch (ours H, retail cut = B signature); coordinator decision
- Trace (binl/rec.txt, record draft differ/00daadd0.cpp, out of class, default flags; diagnostic, not a grade): 211/211 decisions on the
  HEURISTIC (H) path; ??$_Construct@VCCharString@@V1@@std@@ is r=1 (expand) at all 42 push_back sites.
- Retail: _Construct<CCharString> expanded at the FIRST 22 of 42 sites, called (0x0044B110) at the LAST 20 -- a cumulative cut, which
  is the budget-path (B) signature. The record found every /d2inl* knob all-or-nothing on this H route (ATTEMPTS.log in prior/).
- FableWin.pdb register_scripts.obj: Init's S_FRAMEPROC is `marked inline` -> R1: the landable form is in class, emitted lazily in retail.
- So this is the compile-order family in the OTHER direction from 0x00DDD430 / 0x00D886B0: in the one-row out-of-class TU the callees are
  compiled first (H), while retail's in-class Init ran out of budget part-way (B).
- NOT tested (would be the next authoring step, and is the R1 landable form anyway): Init in class in engine/CQ_NewOakValeIntroScript.h
  behind an add-only opt-in, with the ctor (0x00DAAC00) in the same opt-in so the vtable emits Init in a one-row TU (B path, as
  0x00D886B0's c1 was). If that B trace cuts at 22/20 (directly or with a /d2inlT value) the row is authorable; if not, object mode.
- Grades: 0 (count_grades.py). No scaffolding added.
