# runs/oc (DEF52): the 4 out-of-line CActionParam-family ??_G copies made inline (Q50-2 precondition (a))

Rows: 0x00535AB0 0x00535AC0 0x0054DF50 0x00544D20. No tracker move, no table line, no relabel, no T3 line. Leaves unchanged.

## What changes
- **0x00535AB0 / 0x00535AC0 / 0x0054DF50** (row-local CComponent models): the local `class CActionParam` declared `virtual ~CActionParam();` out of
  line, so each TU's pick-any `??_GCActionParam@NUISystem@@UAEPAXI@Z` called `??1CActionParam` (symeq a67f52c89ff8). The dtor is now inline
  `{ }`, as engine/NUISystem_CComponent.h has it (both PDBs: user-declared public virtual). The copy becomes the /O2 inline body (symeq
  47f4026e5097), the same shape as the 22 other category-C copies and retail's own /O2 CActionParamFloat body at 0x0054A480.
- **0x00544D20**: the local `CActionParamULONG` (out-of-line dtor) is replaced by engine/NUISystem_CActionParamULONG.h with the existing opt-in
  FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR (DEF48). Its ULONG and base copies are both the /O2 inline shape 47f4026e5097 (the ULONG copy was
  3690689260c1, out of line). One row-local class fewer.
- The copies stay NEQ against the /Os bodies at the four spelling addresses (retail holds no /O2 body of those classes). This run removes the
  out-of-line second shape only; whether these copies are exempt is the binding's question (RULINGS_NEEDED Q52-2).

## Strict headers: R57-3 parity (RULINGS_NEEDED Q52-1)
0x00535AB0 / 0x00535AC0 / 0x0054DF50 are HEADER_POLICY under strict at HEAD and new alike (row-local CComponent family, the classes the
SHARED_HEADER_AVAILABLE warnings name: evidence/GRADE_*_st.txt); 0x00544D20 is strict RELOCATION_MATCH PASS at both and can land alone.
Unlike eb, three rows edit the row-local model (one dtor line); Q52-1 asks whether parity covers that.

## Gates (evidence/)
- Grades: 4/4 RELOCATION_MATCH PASS non-strict, HEAD and new; strict as above.
- relsym: 1 problem, the made-up `?GrowVectorStorage_54df50@@YAPAXPAXI@Z` of 0x0054DF50, identical at HEAD (FLAGS F52-3).
- ppcheck 4/4 same. No header change.
- pk_all v HEAD: counts unchanged; each of 00535AB0 / 00535AC0 / 0054DF50 gains one NOADDR `??1CActionParam@NUISystem@@UAE@XZ`. With the four
  spellings simulated (x/addrs_bind.tsv) the pk diff v HEAD is that NOADDR line only: no EQ/NEQ change.
- vtgate2 / vtmi: BAD at HEAD and new, the same slots (the Q50-2 family); only the reported copy lengths change.
- R52-1: one LNK2005 `??0CComponent@NUISystem@@QAE@J@Z` between 0x00535AB0 and 0x00535AC0 (both embed 0x005334A0's ctor source), the same at HEAD.
- Tracker (eb + oc stacked): only eb's move. Witness: 2/2. Stock land_check pre: screen OK, stops at the claim line; lcrest PASS.
