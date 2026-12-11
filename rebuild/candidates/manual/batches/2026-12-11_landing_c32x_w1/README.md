# Landing c32x_w1 (2026-12-11): owner 0x008F0B20 CTCTavernGameCardBase::GetCardDef emits a pick-any copy (in place, R-LNK2005-HEADER)

Agent C32X (Codex pass 32 return, unit OWN:008f0b20), coordinator account A, landing group C32XI (session_kit run_template: land_check pre /
land / post), with new row `c32x_w1n` in one commit and `c32x_w2n` in the next. Agent README: AGENT_README.md.

## Row (in place)

| address | leaf (unchanged) | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x008F0B20 | `?GetCardDef@CTCTavernGameCardBase@@QAEXPAV?$CDefPointer@$$CBVCTavernGameCardBaseDef@@@@@Z` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

Both Codex rows 0x008F12D0 and 0x008F18C0 define GetCardDef as a row-local `inline` (a pick-any copy); the HEAD owner defined it strongly, so each
Codex row hit LNK2005 against it. The owner now carries the same `inline` body plus an address-taking helper (the R-LNK2005-HEADER form), so it
too emits a pick-any copy. Bytes and leaf are unchanged; the three new objects link with 0 duplicates (evidence/LINK_batch.txt). No table,
catalog, descriptive or tracker change.

## Coordinator's checks (land_check reports)
- screen ($L/w1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XI done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 1 of 1 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34469, agree_std 5676

## Caveat (R-TUMATE, unchanged from HEAD)
Six landed TU-mates still define GetCardDef strongly (0x008F0B80, 0x008F0BD0, 0x008F0EB0, 0x008F10B0, 0x008F1E30, 0x008F2280); they already
clash with each other and with the old owner at HEAD. This landing does not clear that; queued as the optional unit TUMATE:008f0b20.

## Debt
None.
