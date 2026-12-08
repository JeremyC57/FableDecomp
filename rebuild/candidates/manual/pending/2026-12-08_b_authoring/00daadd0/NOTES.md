# 0x00DAADD0 CQ_NewOakValeIntroScript::Init -- B12A run 17: classification only (0 grades), not held
- FableWin.pdb register_scripts.obj: Init's S_FRAMEPROC is `marked inline` -> R1: the landable form is in class (shared header opt-in).
  The record draft is out of class (heuristic path).
- Retail's residue pattern (record): _Construct<CCharString> expanded at the FIRST 22 of 42 push_back sites, called (0x0044B110) at the LAST
  20 -- a cumulative cut, the budget-path (B) signature; the record found every flag all-or-nothing on the out-of-class (H) route.
- Hypothesis to test next: the in-class R1/R2 form (Init in class; ctor + Alloc in the same opt-in so the vtable emits Init) puts the
  callees on the B path in a one-row TU (as 0x00D886B0's c1 did), where a budget can run out part-way. If the B trace gives 22/20 (or a
  /d2inlS / /d2inlT value does), this row is authorable, not compile order. Not done this run (context).
