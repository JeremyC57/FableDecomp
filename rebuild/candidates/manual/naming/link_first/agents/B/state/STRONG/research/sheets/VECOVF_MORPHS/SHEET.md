# VECOVF_MORPHS: growth of the morph vector maps
Nothing was compiled. 8 rows and one home edited.
| home | element | rows |
|---|---|---|
| 0081CA90 | pair<unsigned long,CSkeletalMorphs::CEntry> | 0081B220 0081D8A0 |
| 0086CB30 | pair<unsigned long,CRandomAppearanceMorph::CTextureMorph> | 0086BC10 0086D6C0 |
| 0086FC00 | pair<EExpressionType,CExpressionSet::CEntry> | 0086F600 0086FFC0 |
| 00720F40 | pair<CSkeletalMorphs::CEntry,float> | home only: QAE -> IAE |
## Names that change
- 0081B220 = `CSkeletalMorphs::Add(unsigned long, const CEntry&)`: Ego_r.pdb 007F9F00, FableWin.pdb 027B85B0. Its body is push_back, Dirty, Sort, which is not CVectorMap::Insert (read).
- 0086F600 = `CExpressionSet::Add(const CEntry&)`: Ego_r.pdb 0085A5C0, FableWin.pdb 028AD7A0 (read). CLongMapValue8 was a stand-in.
- 0086BCC0 and 0086BD20 bind 0086BC10 under a second name (AddTextureMorph): respell the callers. 0086BC90 is right.
- 0081D8A0, 0086D6C0, 0086FFC0 are right.
## Recipe
As in sheet VECOVF_POD, steps 1 to 4 (remove the local vector, growth stub and tag; shared header; `_OVERFLOW_OUTOFLINE`, or `_OVERFLOW_DECL_ONLY` if the bytes hold, which needs no compare). The per-row form is in rows.tsv.
The Insert rows are one-line instantiations on engine/CVectorMap.h (landed form 009B7A50).
## Order
- 0071CF70 emits a copy of 00720F40's body; sheet CTCHEROMORPH makes it a thin row. Do 00720F40 with or after that kit, or leave it out here.
- Sheets SORT_SKELMORPH and SORT_MORPHENTRY edit neighbouring rows, none of these.
- The two header lines (tables.tsv) are guarded and add-only.

STATUS: READY TO TRY (compile the 8 rows; 00720F40 waits for CTCHEROMORPH)
