# Landing c32x_o7own (2026-12-11): GetSubDef<CTavernGameShoveHaPennyDef> owner 0x007D1260 and its two strong TU-mate copies moved to the pick-any header form (in place)

Agent C32X (Codex pass 32 return, unit OWN:007d1260), coordinator account A, landing group C32XM (session_kit run_template: land_check pre /
land / post). It prepares Codex row 0x007D00F0 CTCTavernGameShoveHaPenny::FrameUpdate (run o7), which is held until unit OWN:005ed4a0 clears
a second, pre-existing clash on GetSubDef<CTavernGameDef>. Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | row | change | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|---|
| 0x007D1260 | CDefClassBase::GetSubDef<CTavernGameShoveHaPennyDef> (owner) | shared headers + anonymous-namespace helper (`// Fidelity: scaffolding, not retail`) | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x007CF7E0 | CTCTavernGameShoveHaPenny::NewRound | strong `template <>` copy -> `engine/CDefClassBase_GetSubDef.h` with FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE | MATCH | MATCH | MATCH | PASS |
| 0x007CF9A0 | CTCTavernGameShoveHaPenny::ProcessInput | strong `template <>` copy -> the plain header | MATCH | MATCH | MATCH | PASS |

Ruling R-LNK2005-HEADER (C32W form). At HEAD the owner, NewRound and ProcessInput each defined GetSubDef<CTavernGameShoveHaPennyDef> as a
selection-1 (no-duplicates) COMDAT and already collided with each other, unflagged. Now all 7 definers (the owner and its 6 retail callers)
emit it at selection 2, 182 bytes, one sha1 with relocations zeroed: 0 duplicates (evidence/LINK_o7.txt). pk_all counts as at HEAD;
gained-copy check 0 holds. No source or test includes the three row files. HEAD strict was HEADER_POLICY on the owner, unchanged from HEAD at
pre, so the C32 results check took it with ALLOW_HEAD_POLICY. No table, catalog, self, descriptive or tracker change; no T3 line.

## Coordinator's checks (land_check reports)
- screen ($L/o7own): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XM done; no T3 line, live lock or open claim names any of the 3 rows
- results: RESULTS.tsv has one header and one line per row (3)
- stale: orig/ equals HEAD (6 files); head/payload.json equals a fresh payload for all 3 rows
- stale: HEAD graded into headwd/ and pk_all run on all 3 HEAD objects (pk_head_<addr>.tsv)
- lander: 3 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 3 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 3 rows): rows with a missing pair 0 of 3; control 7 of 7 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34473, agree_std 5675

## Note for later audits
The agent's definer list (pk EQ plus self symbols) missed the strong copies in NewRound and ProcessInput; they were found only by compiling every
retail caller (xrefs). The earlier owner units of this session are queued for that audit (AUDIT:lnk2005-owners).

## Debt
None.
