# scorpion
## Name
- 008c5a50 ??$GetSubDef@VCScorpionKingBattleDef@@@CDefClassBase@@QBE_N...: Ego_r.pdb 0x008253F0 and FableWin.pdb 0x0286CE90 (read), body pushes "CScorpionKingBattleDef" (read). Self is right today, pick-any; the home row is not edited.
## Rows to edit (all with sr/SR9/recipes/<addr>.cpp, all RELOCATION_MATCH on the merged headers)
- 008c44b0, 008c4680, 008d9e30, 008da2e0: the row-local def / pointer models go, the shared CDefClassBase / CDefPointer headers come in; the call then has the real template name.
- 008d9e30: drop the line `#define FABLE_RETAIL_CSPECIALEFFECTSDEF`, no header reads it.
## Settled
- All seven copies (4 recipes, landed 008d9b00 0097bda0 0097c740) are IDENTICAL to the home (compared on existing objects; compare.tsv). No strong copy is left.
- No recipe adds a local class; 008d9e30 and 008da2e0 keep their own mode class, as at HEAD.
- No other sheet touches these rows; all are claimed by B.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY
