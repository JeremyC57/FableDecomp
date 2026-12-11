# Landing c32x_u1 (2026-12-11): the vector<vector<CCard*> > family 0x007DCB10 / 0x007DC600 / 0x007DC650 / 0x007DCAD0 respelt to STLport (in place)

Agent C32X (Codex pass 32 return), coordinator account A, landing group C32XG (session_kit run_template: land_check pre / land / post), with
in-place unit `c32x_t1` and new row `c32x_t1n` in one commit. It clears the hold TRK:007dcb10 on Codex row 0x007DB5C0
CTCTavernGameCardBlackjack::Split (landed next as `c32x_u1n`). Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | catalog name now | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x007DCB10 | `vector<vector<CCard *>>::insert` (allocator spelling; protected `_M_insert_overflow`) | LEAF_MISMATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x007DC600 | `std::__copy_backward<vector<CCard *> *, vector<CCard *> *, int>` (was a CElement12 stand-in) | LEAF_MISMATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x007DC650 | `std::__copy<vector<CCard *> *, vector<CCard *> *, int>` (was a CElement12 stand-in) | LEAF_MISMATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x007DCAD0 | `vector<vector<CCard *>>::push_back` (was a CElement12 stand-in) | LEAF_MISMATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

The bodies are unchanged; only the spellings move. Seven table `replace` lines (apply_table --dry: 0 misses, no new multi-target symbol).
Tracker: six moves to agree_std (0x007DC350, 0x007DC3F0, 0x007DC600, 0x007DC650, 0x007DC9A0 from split_unknown; 0x007DCAD0 from standin).

## Coordinator's checks (land_check reports)
- screen ($L/u1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XG done; no T3 line, live lock or open claim names any of the 4 rows
- results: RESULTS.tsv has one header and one line per row (4)
- stale: orig/ equals HEAD (8 files); head/payload.json equals a fresh payload for all 4 rows
- stale: HEAD graded into headwd/ and pk_all run on all 4 HEAD objects (pk_head_<addr>.tsv)
- lander: 4 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 4 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 4 rows): rows with a missing pair 0 of 4; control 7 of 7 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 14 expected moves; agree_pdb 34466, agree_std 5676

## Naming
0x007DCAD0 push_back rests on shape and callees only (it calls 0x007DC350 and 0x007DC9A0 with `(_M_finish, x, __false_type(), 1, true)`,
STLport's push_back; retail never calls it directly). After the gates passed the coordinator registered it in
`rebuild/oracles/descriptive_names.tsv` (basis `one-source:stlport-shape-and-callees`), so it reads agree_descriptive, not agree_std.

## Debt
None. `rebuild/oracles/reloc_audit.tsv` (generated, not refreshed by landings) still names the old CElement12 symbols.
