# Landing DEF28 (2026-12-07): cs (16 CList vftable slot owners) and cc (the CList ctor / copy ctor / ??_G unit)

| record | rows | kind |
|---|---|---|
| this (cs) | 16 of landing def27_lr's 22 CONFLICT slot owners (0x005383A4, 0x0053843B, 0x00538465, 0x00536B22 protected ExecuteActions, 0x0053CDC3, 0x0053CDE1, 0x0053CDE8, 0x0053CDF2, 0x0053CE17, 0x0053CE24, 0x0053CE2B, 0x0053CE5F, 0x0053CE66, 0x0053CE6D, 0x005362F2 / 0x0053633E QAE -> UAE): each landed row was a row-local model, so each is a port onto engine/NUISystem_CList.h (no header change); 6 made-up binder deletes; relabel x14 | port x16 |
| `..._def28_cc` | CList(long) 0x0053B63E and CList(const CList&) 0x0053B717 ports (drop the three made-up `?CList*VTable` arrays), `??_GCList@NUISystem@@UAEPAXI@Z` 0x0053CFA6, adjustor thunks `??_ECList@NUISystem@@W3AEPAXI@Z` 0x0053CE87 and `??_ECList@NUISystem@@WBI@AEPAXI@Z` 0x0053CE8F (the CFrontEndList 0x0054DA60 pattern); add-only NUISystem_CList.h `FABLE_RETAIL_CLIST_COPY_CTOR`, NUISystem_CChangingStateComponent.h `FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR` (both ctors user-declared in Ego_r + FableWin); 4 deletes, 1 add; relabel x4 | port x2 + new-spelling x3 |

## Rulings
- **cc /Gr (R27-1 applied):** the five cc rows carry `CompilerFlags = '/O2 /Oy /W3 /Gr'` (FLAGS.tsv); they are the same retail /Gr unit as
  landing def27_lr (with the catalog flags the TU's pick-any `~vector<map<unsigned long,CUIState>>` copy is NEQ 30 v 35 against 0x0053CD46).
  pre ran on the catalog flags, the flags were set before land.
- **0x0053CE8F thunk spelling confirmed.** `??_ECList@NUISystem@@WBI@AEPAXI@Z` is the compiler's adjustor-thunk name for retail's layout
  (adjustor 24); no PDB set has it (Ego_d carves the debug layout's `WCA@`), so it tracks agree_std like 0x0054DA60's thunk, with no
  descriptive line.
- **R28-1 (the held setters):** the PDBs spell `??4?$CCountedPointer@V...@NUISystem@@@@QAEAAV0@ABV0@@Z` (returns a reference). An add-only
  CCountedPointer.h opt-in may change only the inline body of `CCountedPointer& operator=(const CCountedPointer&)` so that /Os expands it; a
  `void operator=` (HEAD's row-local model) is not allowed. If no reference-returning form expands, 0x0053CE97 / 0x0053CED4 and ShareData
  0x0053CEAE stay held (`PRIORITY def29`).

## Coordinator checks
Header bases unchanged since the agent's worktree (b26c3b7cd2); hdrcheck2 `=same`, includer proofs 422 + 167, 0 differ (agent). land_check pre
PASS x2 (cc on the catalog flags); land 16 + 5, 0 held. pk: cc 0 NEQ; cs's two findings are the gained pick-any `_List_iterator_base` copies in
0x00536B22, whose symeq hashes (fcaef948326e, 032155c953b9) equal the ones landing def27_lr proved identical to HEAD's 0x00535F38 and landed
0x0042B707 (evidence/SYMEQ_coord.txt): NF532-4 identity waiver. Witness OK x2; cc derived 21 slot lines, slotscreen kept 18, the two `??_E`
lines skipped, 16 applied (DERIVED_TABLE_CHANGES_applied.tsv in cc). Tracker exactly the 22 expected moves before and after the derived lines
(agree_pdb 33,678, agree_std 5,490). After both runs the only CList CONFLICT slots left are 154 / 155 / 160 (the held rows).

## Open (`PRIORITY def29`)
The setters 0x0053CE97 / 0x0053CED4 with ShareData 0x0053CEAE (R28-1); RestoreState 0x00536C64 (identify the type-7 child class first);
campaign run 3 rest (0x0053852B, 0x00587A41, 0x0053D200, 0x0053DDD0); runs 4-5 as full ports; 0x0062A180 and the CWorld rows.
