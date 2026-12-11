# Landing c32x_t1 (2026-12-11): the std::sort<CCharString*> family 0x005E3A50 / 0x005E3740 / 0x005E20C0 respelt to its STLport templates (in place)

Agent C32X (Codex pass 32 return), coordinator account A, landing group C32XG (session_kit run_template: land_check pre / land / post), with
in-place unit `c32x_u1` and new row `c32x_t1n` in one commit. It clears the hold TRK:005e3a50 on Codex row 0x006A03A0
CCreatureAction_UseObject::Initialise. Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | catalog name now | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x005E3A50 | `std::sort<CCharString *>` | LEAF_MISMATCH (global `?sort@@` stand-in) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x005E3740 | `std::__introsort_loop<CCharString *, CCharString, int, std::less<CCharString>>` | LEAF_MISMATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x005E20C0 | `std::__insertion_sort<CCharString *, std::less<CCharString>>` | LEAF_MISMATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

Seven table `replace` lines move the family's callers from the global stand-in spellings to the std:: template spellings. Tracker: eight
moves to agree_std (the three rows plus 0x005E0580, 0x005E0650, 0x005E19A0, 0x005E1A40, 0x005E2EB0).

## Coordinator's checks (land_check reports)
- screen ($L/t1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XG done; no T3 line, live lock or open claim names any of the 3 rows
- results: RESULTS.tsv has one header and one line per row (3)
- stale: orig/ equals HEAD (6 files); head/payload.json equals a fresh payload for all 3 rows
- stale: HEAD graded into headwd/ and pk_all run on all 3 HEAD objects (pk_head_<addr>.tsv)
- lander: 3 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 3 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 3 rows): rows with a missing pair 0 of 3; control 7 of 7 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 14 expected moves; agree_pdb 34466, agree_std 5676

## Debt
None.
