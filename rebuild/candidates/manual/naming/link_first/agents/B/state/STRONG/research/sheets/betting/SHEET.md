# betting
## Name
- 007e5820 ??$GetSubDef@VCBettingDef@@@CDefClassBase@@QBE_N...: Ego_r.pdb 0x007E0C60, FableWin.pdb 0x0279B4D0 (read), body pushes "CBettingDef" (read). Self right, pick-any, home not edited.
## Rows to edit (sr/SR9/recipes/<addr>.cpp, all RELOCATION_MATCH on the merged headers)
- 007e4e30: its own strong copy of the home becomes the shared pick-any body.
- 007e50c0: same port; own self changes to ?GetBet@CTCBetting@@QAE?AVCWideString@@XZ (Ego_r and FableWin name lists hold this spelling). File name keeps "GetBetText": leave it.
- 007e5680: row-local def models replaced by the shared headers.
## Settled
- 007e5230 and 007e5570 bind the right name already. All copies IDENTICAL (compare.tsv).
- No other sheet touches these rows; all are claimed by B.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY
