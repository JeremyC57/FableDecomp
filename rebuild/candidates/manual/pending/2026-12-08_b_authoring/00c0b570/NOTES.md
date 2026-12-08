# Run 18 (B12A) -- best still v/k17.cpp DIFFER(435v435) 15 hunks (regraded; 17 grades total). Probes only (r18/, fas.py + score.py):
- m_target stored inside each arm (p1, 29 diffs), m_coef[0] before m_target (p2, 18 = k17), m_target = WrapAngle(target) (p3, 19): no gain.
- Flags /G5 /G6 /GB /Ow /Ox /Ob1 /QIfist /Qpar = k17 (18); /G7 20; /Oa 136; /arch:SSE(2) 119+. Residue is one global pattern in BOTH
  scheduled blocks: retail issues an x87 op before each ready integer op (incl. the tail: fstp [esp+0Ch]; fxch; mov eax,[esp+0Ch]),
  ours issues the integer op first. No source position moves it (run 6/7 sweeps); looks like a scheduler tie-break/latency model
  difference, not a spelling. Recommend the coordinator park it for B12F or object-mode/compiler-build questions.

# Run 7 (B12A, 2026-12-08) -- best v/k17.cpp DIFFER(435v435) 15 hunks (same length); 16 grades total; left `working` (not escalated)
- k17 = k15's member order (m_target, m_coef[0], m_coef[1], m_targetRate, m_time, m_duration) + final m_coef[4]=X, [3]=Y, [2]=Z:
  retail's byte count and its Z spill + fxch; only the scheduling of the int stores (middle block) and of `mov eax` / the Y store remain.
- Brief check done first: FableWin.pdb / Ego_r.pdb / Ego_d carved names have no CRampedParam or libpk symbol; a constant search
  (0.001 with 1/3 and 1/6 as float or double, one function) finds this body only in Fable.exe, none in FableWin.exe / ego_r.exe /
  Ego_d.exe. So no debug-build statement order exists for libpk; the landed SetImmediate order (m_target, m_value, m_coef[0], ...)
  is the only sibling style, and it does not fix the order here.
- Grades 14-15 (ten-grade note): best moved 427 -> 433v435 by the six-member-store sweep (m_time before m_duration fixes the rhs
  operand order `fld [esi+20h] ; fmul [esi+18h]`) and the final Y, X, Z order. What did not move: any member / final order, local
  copy of time, member-sourced time reads, 14 compiler flags. Residue unchanged in kind: the t2/t3/t4 block's integer stores sit
  one x87 instruction early (identical instruction multiset and register use), and the last three stores lack retail's
  `fxch st(1)` with X, Z (integer copy of the spilled coef.Z), Y. Pure list-scheduler outcome; no evidenced source form left to try.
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
