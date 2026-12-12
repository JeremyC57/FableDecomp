# Landing c32x_pn1 (2026-12-11): placement operator new in 0x00ABCC20 C3DMeshFileGroupChunk::AddVertex made inline (in place)

Agent C32X (Codex pass 32 return, unit OWN:00abcc20), coordinator account A, landing group C32XO (session_kit run_template: land_check pre /
land / post), with new rows `c32x_tp2` in one commit and `c32x_tp3` in the next. Agent README: AGENT_README.md.

## Row (in place)

| address | leaf (unchanged) | HEAD strict | new strict | HEAD plain | new plain | test |
|---|---|---|---|---|---|---|
| 0x00ABCC20 | AddVertex (short leaf; no `// Leaf:` line) | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

The row defined placement `operator new(unsigned int, void*)` without `inline`, so its object carried a strong (selection-1) copy; Codex
rows 0x00AE1A90 and 0x0096A8B0 emit it pick-any, so linking them together gave LNK2005 (found by the agent's new non-template strong-copy
index; the template index missed it). The fix is the one word `inline`, the spelling 2,238 other landed TUs use. pk_all as at HEAD (1 EQ to
retail 0x00405C10, 4 NOADDR); gained-copy check 0 holds; link 1 duplicate at HEAD, 0 after (evidence/LINK_pn1.txt). Strict stays HEADER_POLICY
as at HEAD (the row models three classes locally), so the C32 results check took it with ALLOW_HEAD_POLICY. No table, catalog, self,
descriptive or tracker change.

Caller census (evidence/CALLERS_pn1.txt): retail call sites in 0x009F7890 and 0x009F7AD0; 0x009F7AD0 carries no copy; 0x009F7890 carries a
pick-any 8-byte copy whose body differs from retail's 5 bytes (pre-existing, not a duplicate). The retail owner 0x00405C10 is landed as the stand-in
`CFourierAnalysis_00405c10`, so it emits no `??2` (queued: STANDIN:00405c10).

## Coordinator's checks (land_check reports)
- screen ($L/pn1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XO done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 1 of 1 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34474, agree_std 5675

## Debt
None.
