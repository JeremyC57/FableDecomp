# Landing c32w_h3_cscriptthing (2026-12-11): C32W in-place unit h3_cscriptthing: CScriptThing IsAlive and ctor

Agent C32W (Codex pass 32 return, ruling R-LNK2005-HEADER: port the landed strong definers onto their headers so the held Codex rows link),
coordinator account A, landing group C32WH4 (session_kit run_template: land_check pre / land / post). Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | old leaf | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|---|
| 0x004AB130 | `?IsAlive@CScriptThing@@UBE_NXZ` | `?IsAlive@CScriptThing@@UBE_NXZ` | MATCH | MATCH | MATCH | PASS |
| 0x006E7B40 | `??0CScriptThing@@QAE@XZ` | `??0CScriptThing@@QAE@XZ` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

## Form
The nf86 / nf88 / nf387 pick-any form (GOTCHAS): the owner row includes the shared header body the held Codex rows use and emits it
out of line as a pick-any COMDAT through an anonymous-namespace helper marked `Fidelity: scaffolding, not retail`, so the held rows' own
pick-any copies no longer collide with a strong definition (LNK2005). No header changed.

## Coordinator's checks (land_check reports)
- screen (/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/land/C32WH4/h3_cscriptthing): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32WH4 done; no T3 line, live lock or open claim names any of the 2 rows
- results: RESULTS.tsv has one header and one line per row (2)
- stale: orig/ equals HEAD (4 files); head/payload.json equals a fresh payload for all 2 rows
- stale: HEAD graded into headwd/ and pk_all run on all 2 HEAD objects (pk_head_<addr>.tsv)
- lander: 2 landed, 0 held; no table step
- pk_all --leaf on all 2 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 1 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 2 rows): rows with a missing pair 0 of 2; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34447, agree_std 5659

T3_PORT_QUEUE lines naming a row were set aside for the land and restored byte-identically (R47-2 / R58-2; group's aside.json).

## Debt (unchanged by the port)
- pk NEQ `??_GCScriptThing@@UAEPAXI@Z` (landed self 0x004AB170) in the 0x006E7B40 object: NEQ in HEAD's object too (RN564-2 debt line, UNEXPECTED.txt).
- vtgate2 BAD on CScriptThing vftable 0x01238C8C at HEAD and after: 15 slot owners with stand-in selves (ruling R-VT-SLOTDEBT: a slot-owner respell unit comes next; the five held CScriptThing rows wait for it).
