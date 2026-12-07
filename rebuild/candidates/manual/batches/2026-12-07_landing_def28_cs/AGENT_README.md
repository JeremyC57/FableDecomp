# runs/cs (DEF28, BRIEF_DEF28 scope 1): the CList vftable CONFLICT slot owners, ported onto engine/NUISystem_CList.h (16 rows)

Worktree wt_DEF28. Sixteen of landing def27_lr's 22 CONFLICT slot owners (its NAME_FIXES.tsv), each respelt to its PDB name by a port onto
the shared header (the HEAD rows were row-local models: `struct T`, `CClass_0053cde8`, `CChangingStateComponent_<addr>` etc., so the change
is a port, not R522-7). No header change: FABLE_RETAIL_CLIST (+ CMANAGER for 0x00536B22, STLP_VECTOR_PUSHBACK_OUTOFLINE for the three
AddChild rows, as the landed CList::Initialise 0x0053B91E). Every row keeps `#pragma optimize("s", on)`; no `optimize("y", off)` is needed
(VC7.1 /Os picks the ebp frame of 0x005383A4 / 0x0053843B / 0x00538465 / 0x0053633E itself, DEF27's finding). No /Gr (no pick-any NEQ).

| rows | slot (??_7CList@NUISystem@@6BCUIInterface@1@@) | new self (Ego_r + FableWin name sets) |
|---|---|---|
| 0x005383A4 / 0x0053843B / 0x00538465 | 60 / 145 / 146 | AddChildDynamically / AddNonScrollingChild / AddNonScrollingChildDynamically (CCountedPointer<CComponent>&) |
| 0x00536B22 | 131 | ExecuteActions (protected, MAE): CManager::GetInstance()->Action(*it) over the list |
| 0x0053CDC3 / CDE1 / CDE8 / CDF2 / CE17 / CE24 / CE2B / CE5F / CE66 / CE6D | 142 / 148 / 149 / 150 / 158 / 163 / 164 / 175 / 176 / 177 | the inline getters / setters (GetSelectedChild ... SetInitialPositionDummy) |
| 0x005362F2 / 0x0053633E | 169 / 179 | AreThereAnyDeletions / ScrollToLastChild (HEAD QAE -> UAE) |

- Grades (evidence/): strict headers + strict leaf MATCH PASS x11, RELOCATION_MATCH PASS x5, no warning; HEAD strict was HEADER_POLICY x6 /
  LEAF_MISMATCH x10. Tests: HEAD's standalone tests unchanged (registered PassPatterns kept).
- relsym: 16 objects, 0 problems. No ??_7 in any row object (llvm-nm, evidence/NM_VFT.txt; out-of-line member definitions only).
- pk: one gain, 0x00536B22's two pick-any `std::_List_iterator_base` members (?_M_incr 0x0041C7A0 7 v 7, ??9 0x0041C7C0 18 v 22), not
  leaf-referenced, symeq-identical to the landed 0x0042B707's copies (evidence/SYMEQ_iter.txt; the def27_lr NF532-4 waiver, same hashes
  fcaef948326e / 032155c953b9).
- TABLE_CHANGES: 6 deletes, the row-local binders `CChangingStateComponent_<addr>` / `CRetailPointerVector_<addr>` witnessed by 0x005383A4 /
  0x0053843B / 0x00538465 (census: each spelling only in its own row). The new call targets (AddChildDynamically 0x0052CAB0, AddChild
  0x00533B50, vector push_back 0x00486024, GetInstance 0x0041E5F2) are already bound under their PDB / STLport spellings.
- relabel.tsv: 14 catalog names off stand-ins (`vfunc_NNN`, `_unattributed::vfunc_149`, `CList::ScrollToLastChild`) -> NUISystem::CList::<PDB name>.
- EXPECTED_MOVES (gen/trkruns.sh, relabel + SELF_SYMBOLS + TABLE_CHANGES applied, run sources swapped in): 16 moves (13 standin -> agree_pdb,
  3 agree_unverified -> agree_pdb), measured without derived lines.
- Derived slot lines: HAND_TABLE_CHANGES_DERIVED_expected.tsv (informational) lists the 16 CList vftable slot pairs held CONFLICT in def27_lr;
  cs emits no vftable, so the slot reader derives them from ~CList 0x0053B7F0 (or run cc's TUs). After cs they equal the selves. Measured with
  them applied as HAND lines (cs, then cc with its 2 thunk slots): the moves are identical to EXPECTED_MOVES.tsv (evidence/MOVES_with_derived.txt).
