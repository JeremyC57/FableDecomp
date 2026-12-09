# 0x00875FB0 NCameraModes::DrawSquare (B13A run 2) -- RELOCATION_MATCH, stock flags, 5 grades
What made it match: symptom = every instruction equal, the loop set-up (xor ebx,ebx / mov [esp+18h],ebx / lea esi,[esp+94h]) issued
  after r_lx_p.Y's store instead of with the x87 pops after r_lx_p.X's store (0x008760C0); cause = c2's first 81-tuple scheduling
  region ended 5 tuples too late (c2 region probe: ours cut after `fld; fadd` of r_lx_p.Y, retail's cut must sit just before
  `fstp` of r_lx_p.X). Source form = five no-code PAREN tuples ahead of the cut, all in existing C3DVector.h opt-ins:
  FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29 (FableWin: Cross 0x01D8E950 forwards to operator^) + ..._ORIGINAL_GROUPED_CROSS_PASS22
  (3 grouped cross components) + ..._SCALE_X_PAREN (grouped X product of operator*(float): lx_p*cos, ly_p*sin = 2). `// Bracket:` line
  in the source (owner 2026-11-19 bracket lever). The replayed schedule of the probe predicted retail's order before the grade.
- Test: 00875fb0_test.cpp (pass24 fixture + the three opt-ins), vt PASS; mutants (scale 0.55, r_lx_p with -) FAIL.
- Hand-back: payload.json / oracle.tsv (module NCameraModes, method DrawSquare); strict vland RELOCATION_MATCH PASS, no WARN / RELOC_.
- Pick-any: both tools: ??_H 0x004038C0 EQ; NEQ ?Cross@C3DVector 0x00C25860 (57 b) and ??0CEnginePrimitiveLine 0x004C3090 (133 b),
  neither referenced by the leaf (only .debug$F), both bound at HEAD and both emitted (NEQ) by the unchanged baseline draft too:
  debt under the 2026-11-21 rule (not leaf-bound, bound at HEAD). The Cross copy's bytes change with the grouping (still NEQ; retail's
  out-of-line Cross computes Z,Y,X, landed 0x00C25860 needs a fitted reference form).
- Tools (lane, not grades): sched/t15.py (c2 region DAG dump, from hand892 t11/t13), sched/pr.sh (probe + sim.py replay), host2.py.
- Final source declares `C3DVector pt[4]` before lx_p, where FableWin constructs it (??_H right after theta); grade 5 = RELOCATION_MATCH,
  hand-back / vland / pick-any rerun on it (same results). FableWin listing: fw_dis.txt.
- Doubt: same-file siblings 0x00875690 (CROSS_XZ_GROUP + SUBTRACT_XY_GROUP) and 0x00875B10 (SCALE_NAMED_RESULT) landed with other
  C3DVector texts, so these opt-ins have no same-TU precedent (one TU would have one operator text; object mode will show it).
- No NAME_FIXES (0x007617A0 already binds DrawSquare). Name: Ego_r + FableWin + Ego_d.

# 0x00875FB0 NCameraModes::DrawSquare (B13A run 2)
Lessons that apply:
- FableWin's `xor; je; jmp end` before a `for` = the VC6 for-scope macro (`if (0) ; else for`); no bytes at /O2 but changes c2 block
  frequencies (B24 brief): not tried by any earlier pass on this row.
- FableWin declares `C3DVector pt[4]` before lx_p (vector ctor iterator first); alone it was measured neutral (pass24 #19).
- Residue is pure scheduling (all instructions equal): the c1=0 / &pt[0] tuples sit after r_lx_p.X in retail, after r_lx_p.Y in ours.
- Measured negative already (pass24 PROBES, e17 NOTES): operator grouping / named temps / paren variants / loop shapes; do not repeat.
- FableWin (later build) uses double constants and `/ 2.0`; retail uses float constants and `* 0.5f` (scale_factor) - keep retail's.
