# runs/cc (DEF55): 0x00535AB0 / 0x00535AC0 ported onto engine/NUISystem_CComponent.h (Q52-1, PRIORITY def53)

Rows: 0x00535AB0 `??_ECComponent@NUISystem@@W3AEPAXI@Z`, 0x00535AC0 `??_ECComponent@NUISystem@@WBI@AEPAXI@Z` (the two CComponent adjustor
thunks). Leaves unchanged. No table line, no relabel, no T3 line, no header change, no flags change (no `// Flags:` change; catalog
CompilerFlags unchanged). **0 tracker moves.** Tests unchanged (orig/).

## What changes
- Each row was a row-local model (local STLport set / map / list / vector, C2DVector, CRGBColour, CObserver, CActionParam, CDeletion and a
  CComponent, with made-up enumerators ACTION_PARAM_COMPONENT / DELETION_METHOD_NONE) that strict headers rejected (HEADER_POLICY at HEAD).
- Now the TU is the landed CComponent::CComponent(long) 0x005334A0 source verbatim (its 15 opt-in defines, the shared
  engine/NUISystem_CComponent.h, PDB enumerators UI_ACTION_PARAM_TYPE_COMPONENT / CDeletion::UI_DO_NOT_DELETE): the vtable (and so both
  thunks) is emitted where the ctor is defined, as before. Only the thunk is the row.

## Gates (evidence/)
- Grades: RELOCATION_MATCH PASS non-strict HEAD and new; strict: HEAD HEADER_POLICY (C2DVector / CRGBColour / CObserver), **new strict
  RELOCATION_MATCH PASS** (GRADE_*). The one WARN (RELOC_NAME `??_ECComponent@NUISystem@@UAEPAXI@Z` -> 00535c10 labelled
  `scalar_deleting_destructor`) is at HEAD too.
- relsym: 2 objects, 0 problems. ppcheck 2 same. vtgate2 / vtmi: GATE2 BAD at HEAD and new alike, for the base CActionParam slot only
  (the Q50-2 exempt /O2 copy; F54-7). Per vftable (VTGATE2_SLOTS.txt, vtmi): CComponent's CObserver table 1 BAD -> 8 OK, its primary table
  1 BAD -> 134 OK, ??_7CUIInterface 1 BAD -> 3 OK (the ??_ECUIInterface copy is now EQ at 0x0052E360); nothing goes OK -> BAD.
- pk_all v HEAD: 2 EQ / 3 NEQ / 21 NOADDR -> 8 EQ / 13 NEQ / 90 NOADDR. The 10 new NEQ are the shared-header STLport / CCountedPointer /
  CDeletion COMDAT spellings (bound at the 0x0042xxxx owner rows) the row-local model never emitted.
  **Every NEQ copy is one a landed object already emits symeq-identical:** SYMDIFF_vs_005334a0.txt, each new object v 0x005334A0's
  object compiled at this HEAD: `SAME 112` (all 112 function symbols, relocations included; nothing gained or lost).
- pk against the main repo's current bindings (PK_MAIN.txt, FABLE_ROOT=/home/user/FableDecomp): identical counts and verdicts.
- Q52-2 / RETAIL_DISCARDED (Q3CHAIN_cc.tsv, q3chain.py on the new objects, the `??_E` weak records read from each object): the base
  `??_GCActionParam@NUISystem@@UAEPAXI@Z` copy in each new object is REACH, symeq 47f4026e5097, with the chain `??0CComponent@NUISystem@@QAE@J@Z (EQ@bound
  0x005334A0) -> ??_7CActionParam -> slot ??_ECActionParam =weak=> ??_GCActionParam`: the lines `bb 00535ab0` / `bb 00535ac0` hold unchanged.
- R52-1 link (LINK_R52_*.txt): the two thunk objects with 0x005334A0's object, both orders: the same 2 LNK2005 `??0CComponent@NUISystem@@QAE@J@Z`
  at HEAD and new (each TU defines the ctor out of line, as at HEAD). Nothing new. (DEBT: see DEBT.tsv D55-1.)
- Tracker (x/trk_cc): 0 moves. Witness (WITNESS.txt): reproduced 1 / 1 leaf; rows with a missing pair 0 of 2. Derived SLOT_TABLE_CHANGES_1.tsv
  holds two `??_E` slot adds (`??_ECActionParam@NUISystem@@UAEPAXI@Z` 0041c88f, `??_ECUIInterface@NUISystem@@UAEPAXI@Z` 0052e360): all
  `??_E`, not applied (as the DEF54 landing); not in EXPECTED_MOVES.
- land_check pre: screen OK, stops at the claim line (coordinator); lcrest PASS (evidence/land_check_*.txt).
