# Landing c32x_d6b (2026-12-11): owner 0x00A57140 C2DLineF::GetPointOnInfiniteLine re-authored as the Option S owner of lib_line.obj (in place)

Agent C32X (Codex pass 32 return, unit REGATE:D6), coordinator account A, landing group C32XL (session_kit run_template: land_check pre / land /
post), with new row `c32x_d6bn` (0x00A571A0 C2DLineF::GetPointOnLine, an Option S thin row that includes this owner) in one commit.
Agent README: AGENT_README.md.

## Row (in place)

| address | leaf (unchanged) | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x00A57140 | `?GetPointOnInfiniteLine@C2DLineF@@QBE?AVC2DVector@@ABV2@@Z` | MATCH | MATCH | MATCH | PASS (landed test) |

The owner takes Codex's option-s source: it now holds both lib_line.obj bodies in address order (GetPointOnInfiniteLine 0x00A57140, then
GetPointOnLine 0x00A571A0). pk_all: 1 EQ (GetPointOnLine at 0x00A571A0), gained-copy check 0 holds. Callers of both members (GetDist x2,
GetSquaredDist, CSBIAgents::Process, CSBCCorridor::Process) compiled at HEAD reference them undefined, no copies (evidence/CALLERS_d6b.txt).
No table, catalog, descriptive or tracker change.

## Coordinator's checks (land_check reports)
- screen ($L/d6b): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XL done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34473, agree_std 5675

## Debt
None.
