# RS6/FOR_C.tsv against C's plans (2026-12-23)
2,725 names of A's research. 2,164 are in the plans C1 to C7, 497 in their FOR_OTHERS files, 64 in neither (RS6_NOT_IN_PLANS.tsv; 41 of them have a user).
Compared by used name and row (C2, C3, C4, C7): the same decision in 1,821 cases, 163 distinct differences (RS6_DIFFERENCES.tsv):
- 132: A keeps the landed stand-in, C has the PDB or STLport name. C's name goes.
- 7: A left it open, C decides.
- 24: two different names. The `struct pair` and CKeyPairCompareLess forms of C are those of the PDBs. 0x00ADC250 and 0x00AD4D10 belong to B's plans K1_21 and K3_6: B decides. Not decided: `CArray<T>` or `std::vector<T>` for 0x00A3CDD0, 0x00A46790, 0x00A5E2E0 and 0x00AE5D80 (copy constructor or assignment): read from the retail callers before either name is used.
