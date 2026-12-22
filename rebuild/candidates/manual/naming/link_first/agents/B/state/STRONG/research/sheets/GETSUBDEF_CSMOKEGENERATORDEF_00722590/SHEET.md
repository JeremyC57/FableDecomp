# GETSUBDEF_CSMOKEGENERATORDEF_00722590 (covers ..._00722740)
## Name
- 00722d30 ??$GetSubDef@VCSmokeGeneratorDef@@@CDefClassBase@@QBE_N...: Ego_r.pdb and FableWin.pdb hold the spelling (read), body pushes "CSmokeGeneratorDef" (read). Self right, pick-any, home not edited.
## Rows to edit (sr/SR8/recipes/<addr>.cpp, both RELOCATION_MATCH on the merged headers)
- 00722590: shared headers for the def, its pointer and the vector; also gives 00723270 its real name vector<CTCSmokeGenerator::CGenerationPos>::push_back, which is the self of that row.
- 00722740: its strong copy of the home becomes the shared pick-any body.
## Settled
- Take both rows in one kit. Both recipe copies IDENTICAL to the home (compare.tsv).
- No other sheet touches these rows; all are claimed by B.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY
