# 00a3c3b0 C3DAnimationBlendState::SetInterpolate -- RELOCATION_MATCH (B13B run 1, 2026-12-09)

What made it match (symptom -> source form):
- Symptom: three hunks at 0x00A3C57A, copy 3 of the 4x-unrolled blend loop. Retail `fmul; fadd st(1); mov ebp,[esp+34h]; fstp [ecx+0Ch];
  add eax,50h; fstp st(0)`, ours `fmul; mov ebp; add eax,50h; fadd; fstp; fstp`. c2 cuts a scheduling region every 81 IL tuples per block;
  the loop body is one block, so the cut falls inside copy 3's AnimationTime lerp, and its exact place sets where the two integer ops go.
- Cause: the NAMED helper body (`float delta=(new-old)*interp; return old+delta;`) puts its no-code local tuple between fmul and fadd.
  Retail's extra tuple sits after the fadd. Same count, other position: the cut landed one tuple early.
- Fix: the one-expression helper body (no FABLE_RETAIL_GFGETINTERPOLATEDVALUE_NAMED) plus parentheses around BOTH lerp results at the call
  site, `dest.AnimationTime = (GFGetInterpolatedValue(...));` and the same for AlphaWeight (the draft already had them on AlphaWeight).
- Evidence for the helper body: FableWin.pdb's /Od ?GFGetInterpolatedValue@@YIMMMM@Z at 0x01D8E920 is `fld new; fsub old; fmul interp;
  fadd old; fstp [tmp]; fld [tmp]`: the add comes before any store, so no stored delta. The trailing store/load is that debug build's
  float-return spill: ?GFSqr@@YIMM@Z at 0x01ACE080 (`return n*n`) shows the same `fstp/fld`. The header's NAMED comment matched only the
  instruction count (12i), not the order. Doubt for the coordinator: other rows that bind NAMED may want a look; I changed no header.
- Not tried (an untested alternative): a helper body with the whole return parenthesised (as the GFSqr `(n*n)` variant) would put the same
  no-code tuple after the fadd inside the helper, so call-site parens would not be needed. That needs a new header variant; I kept the
  plain call-site spelling instead. A result-local body (`float r=(new_val-old_val)*interp+old_val; return r;`) also fits the FableWin bytes
  (store after the fadd) and might give the same tuple position without call-site parens: untested, the coordinator's call.

Hand-back: payload.json + oracle.tsv (addmatch, no flags). Strict vland self-check: RELOCATION_MATCH PASS, no WARN / RELOC_ / NOT_GENUINE.
Pick-any: pickany_vs_retail all EQ; pk_all 4 EQ, 34 EQ_AMBIG, 43 NOADDR, 0 NEQ. Test r13/00a3c3b0_test.cpp: vt.py PASS; the mutant
r13/mut_test.cpp (AlphaWeight lerp operands swapped) FAILs. Overlay hdr/ is empty (nothing stale). Opt-ins: none beyond the draft's
defines, minus the NAMED define. NAME_FIXES: none.

Diagnostics (disclosed, not graded against retail): toy listings of our own text (r13/toy/h*.cpp / .txt) and the c2 region hook
(r13/sched/reg.py via agent2031 host.py) to place the cut for 11 spellings before grading. Only h10 put copy 3 in retail's order and changed
nothing else in the listing; it graded RELOCATION_MATCH on the first try.

Grades this run: 3 (b0 baseline DIFFER(777v777) 4 hunks; h10 RELOCATION_MATCH; final.cpp = h10 + comment lines, RELOCATION_MATCH).
