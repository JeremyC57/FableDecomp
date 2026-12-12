# Landing c32x_lb1 (2026-12-11): CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound family, part 1: five rows drop their strong copies (in place)

Agent C32X (Codex pass 32 return, unit FAM:lowerbound-tcinterface with LNK:0064bfba folded in), coordinator account A, landing group C32XP
(session_kit run_template: land_check pre / land / post). Part 2 (28 TUs) follows as runs lb2a / lb2b / lb2c; together they clear the
LowerBound hold on six Codex rows (0x00701010, 0x008E28F0, 0x00957C30, 0x00961CA0, 0x0096AC20, 0x009216E0). Agent README: AGENT_README.md.

## Rows (in place)

| address | change | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x00577AC0 | strong `template<>` LowerBound bodies -> engine/CVectorMap.h pick-any opt-ins | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x005A6769 | same | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x005AECC0 | same | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x0064BFBA | same (LNK:0064bfba) | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x0089F300 | wrong strong const body (55 B) -> `inline __declspec(noinline)` with the retail 60-byte body | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |

Census (evidence/CENSUS_lowerbound.txt): 33 landed TUs define the interface-map LowerBound, found by compiling (two text indexes missed five).
pk_all: four rows as at HEAD; 0x0089F300's copy goes NEQ -> EQ at 0x004365B0 (the 6 NEQ debt lines are each also NEQ at HEAD); gained-copy check
0 holds. Link with the 5 rows, both owners and the 9 Codex rows: 2 duplicates at HEAD, 0 now. 0x0089F300's strict HEADER_POLICY is unchanged
from HEAD, so the C32 results check took it with ALLOW_HEAD_POLICY. No table, catalog, self-spelling, descriptive change; no T3 line.

## Coordinator's checks (land_check reports)
- screen ($L/lb1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XP done; no T3 line, live lock or open claim names any of the 5 rows
- results: RESULTS.tsv has one header and one line per row (5)
- stale: orig/ equals HEAD (10 files); head/payload.json equals a fresh payload for all 5 rows
- stale: HEAD graded into headwd/ and pk_all run on all 5 HEAD objects (pk_head_<addr>.tsv)
- lander: 5 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 5 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 6 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 5 rows): rows with a missing pair 1 of 5; control 2 of 2 table lines reproduced (0 through a slot), 0 not
- (group) tracker: FAIL as run, "0 moves, 1 missing": the agent's sim carried `0x004BFFC0 agree_pdb -> split_pdb_multi`, which its HEAD sim
  shows too (a sim artefact from a table line derived from 0x0064BFBA's old ClearMeshEffect call, deleted by z2). The tracker observed no move.
  Re-run with no expected move: **OK, exactly the 0 expected moves** (logs/REPORT_post_tracker_rerun.md). Queued: RESPELL:0064bfba-clearhighlighted.

## Debt
None.
