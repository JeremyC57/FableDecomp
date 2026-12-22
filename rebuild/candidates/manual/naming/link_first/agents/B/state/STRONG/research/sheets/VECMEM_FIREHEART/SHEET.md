# VECMEM_FIREHEART: std::_Construct<CFireHeartPatternDef, CFireHeartPatternDef> (home 00D34EC0)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Name
- `Construct_DefWithByteVector_00d34ec0` -> `??$_Construct@VCFireHeartPatternDef@@V1@@std@@YIXPAVCFireHeartPatternDef@@ABV1@@Z`. The four landed callers 00D34D40, 00D35020, 00F33EF0, 00F34160 (all vector<CFireHeartPatternDef>) bind it already; all 8 calls in the exe come from them (read).
- The member at +0x28 is PadActive, a vector<bool> (engine/CFireHeartPatternDef.h), and 00D34F00 already has the vector<bool> copy constructor as self (read). The "byte vector" of the row text is that.
- FableWin.pdb lists a copy constructor of the class out of line; retail expands it here (read: base call 0046644C, vtable store 012CCC50, member copy). So the element in this row keeps an implicit one.
## Rows to edit (2)
1. 00D34EC0: names only, body unchanged. If the instantiation form changes bytes, keep the function body as the template's body.
2. 00D35020: its same-TU _Construct is a stand-in body under the right name; it would become a differing copy. Declaration only, or the equal body.
## Tables
- self_symbols, build_candidates and labels lines: tables.tsv. The binding line for the right name exists already.
- The vtable symbol of the row changes to `??_7CFireHeartPatternDef@@6B@` (012CCC50): add it to the data names if the other rows of the class do not bind it yet.
## Compare
00D35020 only (if it keeps a body): 37 bytes against the home.

STATUS: READY TO TRY (compile the 2 rows)
