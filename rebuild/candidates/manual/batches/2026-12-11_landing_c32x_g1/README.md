# Landing c32x_g1 (2026-12-11): re-author 0x0062E840 onto engine/CThingSearchTools.h (unit TRK:0062e840)

Agent C32X, coordinator account A, landing group C32XE (session_kit run_template: land_check pre / land / post). Lands in the same commit as
`batches/2026-12-11_landing_c32x_g1n` (the Codex row 0x0062CBB0 this unit clears). Agent README: AGENT_README.md.

| address | old self | new self | plain HEAD -> new | strict HEAD -> new | test |
|---|---|---|---|---|---|
| 0x0062E840 | stand-in (local `CThingSearchToolsMethods` model with a `CResultVector` for the vector) | `CThingSearchTools::GetAllThings<CThingMarker, std::vector<CThingMarker*>, CThingFilter_HasScriptName>` (FableWin, donor 0x023E0FD0: one PDB set) | RELOCATION_MATCH -> RELOCATION_MATCH | HEADER_POLICY -> RELOCATION_MATCH | PASS (landed test unchanged) |

The row now explicitly instantiates the member template from engine/CThingSearchTools.h (ALLTHINGSBODY + _EGOD defines) with the STLport vector,
engine/CThingMarker.h and engine/CThingFilter_HasScriptName.h; no local class remains. pk_all 6 EQ, 22 NOADDR, 0 NEQ; purity genuine.

## Table
One `delete`: the `CResultVector<CThingMarker*>::_M_insert_overflow` stand-in spelling of 0x0062E190 (witness 0x0062E840); the STLport spelling was
already bound. Delete check: the only other source naming that stand-in is 0x00799FB0, which defines its own insert_overflow; regraded at HEAD and
with the line removed, both plain RELOCATION_MATCH, strict HEADER_POLICY as before (evidence/DELETE_PROBE_00799fb0.txt).

## Coordinator's checks (land_check reports)
- holds: claim C32XE done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 1 expected moves; agree_pdb 34464, agree_std 5659
- Tracker: 0x0062E840 standin -> agree_pdb; 0x0062E190 stays split_unknown with one spelling fewer.
- Not cleared by this port: sibling 0x0052B270 (T3 nf312); its split also comes from caller 0x0051F980, a local-model TU with its own std vector.
