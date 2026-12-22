# VECOVF_HELD: the map members over the wound-morph and mesh-volume vectors
Nothing was compiled. 4 rows edited. A released 00A73530 and 00A73840 on 2026-12-22; no row is held any more.
| home | element | rows |
|---|---|---|
| 00759190 (edited by sheet WOUNDENTRY) | pair<EBodyLocation,CWoundMorphs::CEntry> | 007577F0 00759570 |
| 00A72DD0 (right) | pair<CCharString,C3DMeshVolume> | 00A73530 00A73840 |
## Names that change
- 00759570: `Add` -> `CVectorMap<..>::Insert`, FableWin.pdb 01EB0020 (read).
- 00A73530 = vector<pair<CCharString,C3DMeshVolume> >::push_back; landed 00A6D670 binds it so (read). `SNamedChunk` was a stand-in.
- 00A73840 = CVectorMap<CCharString,C3DMeshVolume,..>::Insert. The class instance is in Ego_r.pdb (LowerBound 00B4FEE0); Insert is inferred from the body (push_back of a pair, Dirty at +0x0D). No landed row calls it.
## Recipe
As in sheet VECOVF_POD, steps 1 to 4. The per-row form is in rows.tsv; Insert rows have the landed form 009B7A50.
## Order
- Two independent halves. 007577F0 and 00759570 go after WOUNDENTRY (it respells their one callee; this sheet replaces the bodies).
- 00A73530 and 00A73840 go together, any time; compare the copy of 00A72DD0 in 00A6D670 (compare.tsv).
- 00758220 (thin row) emits a copy of 00759190: WOUNDENTRY edits it.

STATUS: READY TO TRY (compile 00A73530 and 00A73840 now; 007577F0 and 00759570 after WOUNDENTRY)
