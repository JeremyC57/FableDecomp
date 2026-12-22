# GETSUBDEF_CCARRYINGDEF_006a2540
## Name
- 006a2fa0 ??$GetSubDef@VCCarryingDef@@@CDefClassBase@@QBE_N...: Ego_r.pdb and FableWin.pdb hold the spelling (read), body pushes "CCarryingDef" (read). Self right, pick-any, home not edited.
## Row to edit
- 006a2540 with sr/SR8/recipes/006a2540.cpp (RELOCATION_MATCH on the merged headers): shared def headers; the vector call 006a3a70 gets its STLport name (the self of that row).
## Settled
- The recipe calls 006a3f20 as std::sort<pair<long, CIntelligentPointer<CThing> >*, CKeyPairCompareLess<...> >. That is the STLport form, and reloc_bindings has the line (witness 00814260). The self of 006a3f20 is still ?Sort_SElement12_006a3f20@@...: the same mismatch exists at HEAD. Do not widen this kit for it.
- Follow-up, own kit: 006a3f20 to the std::sort spelling with its callees 006a3d30 006a3e00; callers 006a2540 00814260 have it then. 006a3f80 and 006a3fa0 are witnesses of old lines at the same address: look at them first.
- Recipe copy IDENTICAL to the home. No other sheet touches these rows; claimed by B.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY
