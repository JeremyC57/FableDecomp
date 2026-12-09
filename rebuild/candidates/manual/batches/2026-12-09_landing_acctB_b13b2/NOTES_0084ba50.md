# 0x0084BA50 GetAllTCsInRoughArea<CTCPerceiveThing, CFilter_Bind2<IsPerceivingThing, IsNot>, vector<CTCPerceiveThing*> > -- B13B run 2

## What made it match (RELOCATION_MATCH, 2 + 1 grades)
- Symptom: the hand470 local model (b0) DIFFER(702v702) 7 hunks; not landable (local structs, __forceinline).
- Form: the landed list twin 0x0091BA40's define / include set (shared headers, TCSINROUGHAREA_EGOD template) and an explicit
  instantiation with std::vector<CTCPerceiveThing*> (run-1 sibling recipe: 0x00920200 / 0x007C5110). e1 DIFFER(822v702): c2 expanded the
  growth body; e2 + FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE (existing opt-in: STLport's _vector.c body visible, called out of line
  as retail 0x0084BC48 -> 0x0084B6E0) = RELOCATION_MATCH. Stock flags (the caller TU 0x0084A720 has no catalog flags).
- Identity: Ego_r.pdb 0x00526D20 + FableWin.pdb 0x01DE7CC0 name this vector instance.
- Hand-back: payload.json + oracle.tsv (addmatch); strict vland PASS, no WARN / RELOC_; test PASS, mutant FAIL; pk_all 5 EQ (incl. the
  overflow copy 0x0084B6E0, leaf-referenced) + NOADDR only, pickany_vs_retail 4 EQ, 0 NEQ.
- NAME_FIXES.tsv: landed 0x0084B6E0 is spelled with the placeholder element CUnprovenElement_0084b6e0*; this row emits the same bytes as
  vector<CTCPerceiveThing*>::_M_insert_overflow (one address, two names until the respell).
- Debt to mention: the landed caller 0x0084A720 is still a local model (its own stand-in body of this template).
