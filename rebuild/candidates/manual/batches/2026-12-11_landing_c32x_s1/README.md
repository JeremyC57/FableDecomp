# Landing c32x_s1 (2026-12-11): 0x007C8130 respelt to STLport std::__find<CThingGameObject**, CThingGameObject*> (in place)

Agent C32X (Codex pass 32 return), coordinator account A, landing group C32XF (session_kit run_template: land_check pre / land / post). It
clears the hold TRK:007c8130 on Codex row 0x007C81F0 CTCHitOnCollision::OnCollision, landed as `c32x_s1n` in the same commit. Agent README:
AGENT_README.md.

## Row (in place)

| address | old leaf | new leaf | new strict | test |
|---|---|---|---|---|
| 0x007C8130 | `Find_007c8130` | `??$__find@PAPAVCThingGameObject@@PAV1@@std@@YIPAPAVCThingGameObject@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z` | MATCH | PASS |

The STLport random-access `__find` (four-way unrolled) instantiated for `CThingGameObject*`; the catalog name is
`std::__find<CThingGameObject **, CThingGameObject *>` (module `std`). Tracker: standin -> agree_std.

## Coordinator's checks (land_check reports)
- screen ($L/s1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XF done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 4 expected moves; agree_pdb 34466, agree_std 5662

## Debt
None.
