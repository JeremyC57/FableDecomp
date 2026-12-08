# 0x00C0B570 CRampedParam::SetTarget(float, float, float) -- B12A run 6 (2026-12-08)
Lessons applied: shared headers over local structs (libpk/CFader.h FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29, engine CMatrix3x4 /
C3DVector); retail's double homes of a vector's components = an inline by-reference transform with xx/yy/zz copies (CMatrix3x4.h
TransformPoint, FableWin ?TransformPoint@CMatrix3x4@@QBEXAAVC3DVector@@@Z); probe compiles (fas.py + score.py, not grades) for
statement-order search.

- Name: the repo binds ?SetTarget@CRampedParam@@QAEXMMM@Z to 0x00C0B570 (landed caller 0x00C0B880 + the CFader.h opt-in); the pool /
  manifest label CAngleInterpolator::SetTarget is a chunk-265 label. libpk has no PDB: descriptive name (needs a descriptive_names line).
  Other landed rows bind 0x00C0B570 under other spellings (reloc_bindings: ?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMMM@Z,
  ?Set@CSlot_00c0b380@@QAEXPAXJ0@Z, ?SetTarget@CRampedParam@@QAEXPAXJ0@Z, @Sub_Construct@20, ?Select@CGuiTree_00c38600@@QAEXPAX00@Z).
- k1 (shared headers, libpk TransformHelperPoint product order) DIFFER(417v435); k2-k4, k6 (zero-store order, ORIGINAL_COMPONENT_CTOR,
  named r0/r1, LIBPK_IMPLICIT_COPY) same 417v435; k5 (explicit by-value copy) 467v435 worse.
- k7 (m_coef[1]=m_rate before m_targetRate=rate) fixes ecx/eax roles but flips the rhs operand order (fld [esi+18h]).
- **k12 = inverse.TransformPoint(coef) with FABLE_RETAIL_CMATRIX3X4 + TRANSFORMPOINT_LTR: DIFFER(425v435) 14 hunks**: the whole product
  now matches (r0 kept in st, xx/yy copies in the dead arg slots, the `*0.0f` terms). k10 (default accumulating body) 349, k11
  (CMATRIX3X4 parenthesised) 425/20 hunks.
- Final stores: probe order X,Y,Z (k13) gives retail's Z spill through [esp+0Ch] + integer copy; only scheduling left there.
- Probe tools (compiles only, not grades): fas.py (FAS_FLAGS env for extra flags), score.py (masked instruction diff count),
  perm.py / sweep.py / place.py. sweep1.txt: 576 combos of member-store order x final-store order x 12-float ctor x rhs operand
  order: best 19 differing instructions (k14 = sw/4), none better; place1.txt: member stores moved among the t2/t3/t4 lines: no change
  (the scheduler ignores source order there). Flags /G5 /G7 /Ot /Ox /Oi- /Gr: no change or worse; /Op /Os much worse.
  Alias probe (time read through a const reference) worse.
- k14 graded DIFFER(427v435) 15 hunks (13 grades on the row). Residue (k14, side-by-side in the NOTES run 6 session): the SAME
  instruction multiset in the member-store / matrix-fill block, every integer store one x87 instruction EARLIER in ours (retail
  `fmul 0.5 ; fld time ; mov [esi+8],ecx` v ours `fmul ; mov [esi+8],ecx ; fld`), plus the final coefficient stores' order. Pure list-
  scheduler outcome; no source order, form or flag moved it. Next idea: an IL difference that adds one ready x87 node early (e.g. the
  if (m_bAngle) arm written so `m_target` is stored inside each arm, or `target` reassigned in the else arm) -- probe first.
