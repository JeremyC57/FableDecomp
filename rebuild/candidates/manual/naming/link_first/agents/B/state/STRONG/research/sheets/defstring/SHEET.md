# defstring
## Name
- 007e3820 ?TransferIn@?$CPersistTraits@VCDefString@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCDefString@@@Z: Ego_r.pdb 0x00454510, FableWin.pdb 0x019A7A00 (read). The self changes (last parameter is a reference).
## Rows to edit (sr/SR9/recipes/<addr>.cpp, both RELOCATION_MATCH on the merged headers)
- 007e3820: shared header body by explicit instantiation; strong becomes pick-any.
- 00f33480: calls the home by the name above; own self UAE -> EAE (private virtual, both PDB name lists hold EAE).
## Settled
- Strong -> pick-any is allowed: the only landed copy is the one in 00f33480 and its recipe copy is IDENTICAL.
- 007e37f0, 00816000, 00816150 bind the right name of the home already; 00f2d6e0 and 00f333b0 already refer to 00f33480 by EAE. No edit there.
- No other sheet touches these rows; claimed by B.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY
