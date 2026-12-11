# Landing c32w_h12_cbaseclass (2026-12-11): C32W in-place unit h12_cbaseclass: CBaseClass / CInitBaseClass (incl. BAKED 0x0099A410)

Agent C32W (Codex pass 32 return, ruling R-LNK2005-HEADER: port the landed strong definers onto their headers so the held Codex rows link),
coordinator account A, landing group C32WH3 (session_kit run_template: land_check pre / land / post). Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | old leaf | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|---|
| 0x0099A2E0 | `??1CBaseClass@@UAE@XZ` | `??1CBaseClass@@UAE@XZ` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x0099A360 | `?Uninitialise@CInitBaseClass@@IAEXXZ` | `?Uninitialise@CInitBaseClass@@IAEXXZ` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x0099A410 | `?dtor_CInitBaseClass@CInitBaseClass@@QAEXXZ` | `??1CInitBaseClass@@UAE@XZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

## Form
The nf86 / nf88 / nf387 pick-any form (GOTCHAS): the owner row includes the shared header body the held Codex rows use and emits it
out of line as a pick-any COMDAT through an anonymous-namespace helper marked `Fidelity: scaffolding, not retail`, so the held rows' own
pick-any copies no longer collide with a strong definition (LNK2005). No header changed.

## Coordinator's checks (land_check reports)
- screen (/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/land/C32WH3/h12_cbaseclass): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32WH3 done; no T3 line, live lock or open claim names any of the 3 rows
- results: RESULTS.tsv has one header and one line per row (3)
- stale: orig/ equals HEAD (6 files); head/payload.json equals a fresh payload for all 3 rows
- stale: HEAD graded into headwd/ and pk_all run on all 3 HEAD objects (pk_head_<addr>.tsv)
- lander: 3 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf: 0x0099A2E0 / 0x0099A360 clean; 0x0099A410 one NF532-4 finding, **waived (identity)**, below (evidence/PK_POST_0099a410.tsv).
- witness (run alone after the pk stop): re-witness 3 rows, 0 with a missing pair; control 1 of 1 table lines reproduced; PASS.
- (group) tracker against base.json: exactly the 1 expected moves; agree_pdb 34447, agree_std 5659

T3_PORT_QUEUE lines naming a row were set aside for the land and restored byte-identically (R47-2 / R58-2; group's aside.json).

## The BAKED row 0x0099A410 is replaced
The landed 0x0099A410 typed in the counter's retail address (grade `baked_address`, UNMATCHED_NOW.tsv "landed but baked data address").
Codex pass 32's genuine source and test replace it (copied unchanged from the return). The catalog line's PassPattern moves from
`PASS_INITBASE_DTOR` to the new test's `0099a410_TEST PASS` (set by the coordinator between pre and land: the pre stale check compares the
payload, which carries the pattern), and its Module from `_global` to `CInitBaseClass`. The row leaves UNMATCHED_NOW.tsv.

## Table (coordinator correction of the agent's lines)
The agent wrote `remove` (apply_table's action is `delete`) and two `add` lines for one (symbol, target), the second a duplicate; the
first landing attempt applied nothing and was reverted. TABLE_CHANGES.tsv now reads: `replace ?g_count@@3HA -> ?GNoInitClassesInitialised@@3KA`
0x013BCA14 (witness 0x0099A360) and `delete ?g_initCount@@3HA` 0x013BCA14 (witness 0x0099A410); both rows emit the one header spelling, so
one line binds it (Ego_d.pdb public, one PDB set). Agent's copy: TABLE_CHANGES.agent.tsv. Tracker: 0x013BCA14 split_unknown -> split_fixable
(expected). The last stand-in spellings of 0x013BCA14 and of 0x0099A410's callers are the agent's NAME_FIXES (0x0099A490, 0x004E59E1,
0x00419352, 0x004E0A1F): a caller respell unit, not this landing.

## NF532-4 waiver (identity)
The new 0x0099A410 object gains the pick-any `??_GCBaseClass@@UAEPAXI@Z` (its dtor resets the vptr to CBaseClass's vftable, whose COMDAT
brings the scalar deleting dtor). pk reads the copy EQ at 0x004371F0 and NEQ at 0x0099A470 (30 v 31 bytes; retail has two copies). By
evidence/SYMEQ.txt the copy is identical (disassembly + relocations) to the one the landed owner object of 0x004371F0 defines, so it adds no
copy a full link could not already pick (the 2026-12-06 gate practice; precedents def65_mainsa, def67_hover8). Note: the ported 0x0099A2E0
object now carries the same 30-byte form where HEAD's carried the 31-byte form of 0x0099A470 (a held copy, not gained, so not a gate line).
