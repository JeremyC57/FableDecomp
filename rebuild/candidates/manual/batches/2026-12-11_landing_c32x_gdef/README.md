# Landing c32x_gdef (2026-12-11): 0x005EA000 CTCTavernGame::GetDef emits a pick-any copy (in place, one-row header port)

Agent C32X (Codex pass 32 return, unit OWN:005ea000), coordinator account A, landing group C32XN, with `c32x_gdown` and `c32x_o7` in one commit.
Agent README: AGENT_README.md.

## Row (in place)

| address | leaf (unchanged) | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x005EA000 | CTCTavernGame::GetDef | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

A collision already at HEAD, not involving 0x007D00F0: the landed owner was a strong selection-1 copy while eight landed includers emit the
header's inline GetDef as identical 11-byte selection-2 copies. The row drops GETDEF_OUTOFLINE and uses an anonymous-namespace helper marked as
scaffolding (the 0x008C7A70 form). deflink over all symbols of the 19 tavern objects: 0 duplicates with this change, 1 without. pk_all 4 NOADDR
as at HEAD; gained-copy check 0 holds. No table, catalog, self, descriptive or tracker change.

## Coordinator's checks (land_check reports)
- screen ($L/gdef): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XN done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34473, agree_std 5675

## T3_PORT_QUEUE
nf303 `0x005EA000` (WRONGCLASS: the landed caller 0x007D5AD0 binds the made-up `?GetTavernGameDef@CTCTavernGameCardBase@@...`) stays open; it
needs that caller respelt. It was set aside for the land and restored byte-identically (R47-2 / R58-2).

## Debt
None.
