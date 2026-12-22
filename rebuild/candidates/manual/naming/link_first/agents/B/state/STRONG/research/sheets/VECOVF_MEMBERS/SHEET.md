# VECOVF_MEMBERS: growth callers that are themselves vector or map members
Nothing was compiled. 8 rows and one home edited.
| home | element | rows |
|---|---|---|
| 007CA250 | CDefPointer<const CCreatureGenerationFamilyDef> | 007CA350 |
| 00A3D060 | C3DAnimationStateAlpha | 00A3D380 |
| 006FC6A0 (edited by sheet ANIMPAIR) | pair<unsigned long,CSmallVector<NAnimationEvents::CEvent,32> > | 006FCD90 006FCF40 006FA3F0 |
| 00A82480 | pair<unsigned __int64,CANavQuadTreeNode*> (home QAE -> IAE) | 00A837E0 |
| 00AD4100 | QuadricOptimiserInternals::COptimisedFace | 00AD54F0 |
| 00AD4E20 | QuadricOptimiserInternals::COptimisedVertex::CGroup | 00ACA5F0 |
## Names that change
- 00AD54F0: generic `Element` row becomes _M_fill_insert of the element its landed callers already bind (00ACDB80, 00AD6860). QAE, as the shared header emits by default, so no caller changes. Form: 00AD85D0.
- 006FCD90: global vector / pair -> std. Its two callers used stand-ins: 006FA3F0 (EventMap::PushBack), 006FCF40.
- 006FCF40 = CVectorMap<unsigned long,CSmallVector<..>,..>::Insert, FableWin.pdb 023FAFA0 (one PDB). No landed row calls it.
## Recipe
As in sheet VECOVF_POD, steps 1 to 4 (remove the local vector, growth stub and tag; shared header; `_OVERFLOW_OUTOFLINE`, or `_OVERFLOW_DECL_ONLY` if the bytes hold, which needs no compare). The per-row form is in rows.tsv.
- 007CA350, 00A3D380: right names; only the stub growth body goes.
- 00ACA5F0 (/Gr) emits a 41 byte copy against 259 in the home: remove the stub body or port it. HDR_QUADRIC lists the row with "no edit".
- The kit may be split per home. 006FCD90, 006FCF40 and 006FA3F0 belong together, after ANIMPAIR: that sheet respells one callee in 006FCD90, this one replaces the whole body.
- 0085EAA0 / 0085EBB0 are in sheet MAPCELLVEC. The helper homes 00AD1990, 00AD1A00, 00AD19C0 of 00AD54F0 are on SR19's list: SHARED_ROWS.tsv.

STATUS: READY TO TRY (compile the 8 rows; the three 006F rows after ANIMPAIR; 006FA3F0 and 00ACA5F0 are the uncertain ones)
