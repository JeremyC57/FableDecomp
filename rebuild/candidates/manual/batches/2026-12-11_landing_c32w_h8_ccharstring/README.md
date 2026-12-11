# Landing c32w_h8_ccharstring (2026-12-11): C32W in-place unit h8_ccharstring: CCharString members

Agent C32W (Codex pass 32 return, ruling R-LNK2005-HEADER: port the landed strong definers onto their headers so the held Codex rows link),
coordinator account A, landing group C32WH1 (session_kit run_template: land_check pre / land / post). Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | old leaf | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|---|
| 0x00404310 | `?GetCRC@CCharString@@QBEKXZ` | `?GetCRC@CCharString@@QBEKXZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x0099F100 | `??YCCharString@@QAEABV0@PBD@Z` | `??YCCharString@@QAEABV0@PBD@Z` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x0099F180 | `??YCCharString@@QAEABV0@D@Z` | `??YCCharString@@QAEABV0@D@Z` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x009A0430 | `??1CCharStringData@@QAE@XZ` | `??1CCharStringData@@QAE@XZ` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

## Form
The nf86 / nf88 / nf387 pick-any form (GOTCHAS): the owner row includes the shared header body the held Codex rows use and emits it
out of line as a pick-any COMDAT through an anonymous-namespace helper marked `Fidelity: scaffolding, not retail`, so the held rows' own
pick-any copies no longer collide with a strong definition (LNK2005). No header changed.

## Coordinator's checks (land_check reports)
- screen (/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/land/C32WH1/h8_ccharstring): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32WH1 done; no T3 line, live lock or open claim names any of the 4 rows
- results: RESULTS.tsv has one header and one line per row (4)
- stale: orig/ equals HEAD (8 files); head/payload.json equals a fresh payload for all 4 rows
- stale: HEAD graded into headwd/ and pk_all run on all 4 HEAD objects (pk_head_<addr>.tsv)
- lander: 4 landed, 0 held; no table step
- pk_all --leaf on all 4 landed objects (first post run): each `# leaf` line names the row's self; 0 leaf-referenced NEQ; 0 NEQ debt lines
- hand table lines: all 1 HAND_TABLE_CHANGES lines are in the table
- re-witness (slot reader, 4 rows): rows with a missing pair 0 of 4; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34436, agree_std 5659

T3_PORT_QUEUE lines naming a row were set aside for the land and restored byte-identically (R47-2 / R58-2; group's aside.json).

## Table (coordinator)
The first post run failed the re-witness control on `?Append@CBasicStringChar@@QAEXDJ@Z` 0x009A0460 (witness 0x0099F180): the ported
0x0099F180 calls the header spelling `?Append@?$CBasicString@D@@QAEXDK@Z`, already bound at 0x009A0460 (witness 0x0099F3B0). No other landed
object references the stand-in spelling, so the line was removed (HAND_TABLE_CHANGES.tsv) and the witness stage re-run: PASS. Multi-target lines 20 -> 20.
