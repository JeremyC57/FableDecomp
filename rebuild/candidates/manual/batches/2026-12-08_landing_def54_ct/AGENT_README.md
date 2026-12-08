# runs/ct (DEF54): 0x0054DAE0's ctor name, after st (held/str's NAME_FIXES line)
- 0x0054DAE0 respelt from the unscoped const-reference ??0CActionParamString@@QAE@ABVCWideString@@@Z to
  ??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z (Ego_r.pdb + FableWin.pdb, two PDBs; reloc_bindings already binds this spelling
  at 0x0054DAE0, witness 0x00582ACE). Port onto engine/NUISystem_CActionParamString.h with st's two opt-ins: INLINE_CTOR (the in-class body
  engine/NUISystem_CClickable.h's copy has) and INLINE_DTOR (both PDBs: user-declared public virtual). VC7.1 does not inline the ctor at /O2
  and emits it as a pick-any COMDAT through the row's helper `NewActionParamString` (not part of the retail body; its own name keeps it apart
  from the other rows' ?MakeOne@@YAPAXXZ helpers at link), the same copy the landed 0x0054DB10 / 0x0055FEC0 / 0x0055B040 objects emit (EQ at
  0x0054DAE0). Test unchanged (standalone).
- Attempt 1 (evidence/try1_outofline/): the default header form with the ctor defined out of line. Its leaf also matches, but the strong
  definition collides with those COMDAT copies at link (new LNK2005 ??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z, R52-1), so it was
  replaced. With INLINE_DTOR left out the TU also emits an out-of-line String ??_G (calls ??1; NEQ at 0x0054DB10).
- Built on st's overlay (HEADERS = st's two headers; the row defines st's INLINE_CTOR and INLINE_DTOR, so it needs st's header). Land after st.
- Grades: RELOCATION_MATCH PASS ns HEAD and new; strict new RELOCATION_MATCH PASS (HEAD strict LEAF_MISMATCH: the `??0CActionParamString@`
  prefix leaf).
- TABLE_CHANGES.tsv: delete ??_7CActionParamString@@6B@ 01249520 (witness 0054dae0): the old row-local model's unscoped vftable; the port
  references ??_7CActionParamString@NUISystem@@6B@, already bound at 01249520 (witness 0054db10). The other ??_7CActionParamString@@6B@ line
  (012b4e80, witness 00c32ba0, the global CActionParamString) stays. No other landed source uses the unscoped spelling for 0x01249520
  (0x0056F615 / 0x0059A238 model it inside namespace NUISystem).
- Tracker (x/trk_stct, st + ct stacked; x/trk_ctonly alone): exactly 2 moves, split_fixable -> agree_pdb: 0x0054DAE0 (the self) and
  0x01249520 (the vftable: one spelling left). EXPECTED_MOVES.tsv.
- pk_all: the new object gains ??_GCActionParamString (EQ at 0x0054DB10 under the simulated String binding), ??_GCActionParam (NEQ at
  0x0041C88F under the simulated base binding: the /O2 base copy every /O2 family TU emits; reachable through the String ??_G, see the base
  binding's RETAIL_DISCARDED lines), two NOADDR CActionParam COMDATs (??0 typed ctor, ??1) and the NOADDR helper. Same verdicts against the main
  repo's bindings (PK_MAIN.txt). vtgate2 slots: String OK, base BAD (that /O2 copy). relsym 0; ppcheck same.
- Witness (sim, st + ct stacked): 2 / 2 table lines reproduced; 2 derived ??_E slot lines (HP26), not applied (DEF53 precedent).
- R52-1 links (evidence/LINK_R52.txt; st + ct + bb new objects with the other five family selves, both orders, v the HEAD objects): the same
  5 LNK2005 at HEAD and new (the shared ?MakeOne@@YAPAXXZ stand-in helper, F51-4); nothing new.
- land_check pre stops at the claim line (no DEF54 claim line); lcrest PASS.
