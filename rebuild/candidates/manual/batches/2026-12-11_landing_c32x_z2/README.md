# Landing c32x_z2 (2026-12-11): 0x004BFFC0 respelt from the `_Forward` stand-in to NGraphicAppearance::CTCGraphicAppearance::ClearHighlighted (in place)

Agent C32X (Codex pass 32 return, unit RESPELL:004bffc0, raised by run w2n), coordinator account A, landing group C32XK (session_kit
run_template: land_check pre / land / post), with in-place unit `c32x_z1` in one commit. Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | change | new strict | new plain | test |
|---|---|---|---|---|
| 0x004BFFC0 | self `_Forward` -> `?ClearHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z` (Ego_r + FableWin) | RELOCATION_MATCH | RELOCATION_MATCH | PASS (new linked test, 15 cases, pattern `PASS_004bffc0` kept) |
| 0x00646709 | local model moved into `namespace NGraphicAppearance`, calls ClearHighlighted | HEADER_POLICY (as HEAD) | RELOCATION_MATCH | PASS |
| 0x0079EAA0 | same | HEADER_POLICY (as HEAD) | RELOCATION_MATCH | PASS |
| 0x007CC120 | same, plus the namespaced RemoveTintColour | HEADER_POLICY (as HEAD) | RELOCATION_MATCH | PASS |

0x004BFFC0 uses the header's inline body (under ORIGINAL_CURSOR_HELPERS) and emits it pick-any through a scaffolding address helper (the w1 form);
an out-of-line definition was a strict COMDAT and clashed with landed 0x0064BFBA's identical copy, so both are now selection 2, same bytes,
0 duplicates. The three callers keep HEAD's HEADER_POLICY strict grade (their local models; bodies unchanged), as callers in runs a868, b1 and
h12r did; fixing their headers is outside this unit.

## Table (two deletes, witnessed in the run)
- `?ClearMeshEffect@CTCGraphicAppearance@@QAEXPAX@Z` 0x004BFFC0 (witness 0x00646709): the namespace-less stand-in (reloc_audit RELOC_CONFLICT).
- `?RemoveTintColour@CTCGraphicAppearance@@QAEXPAX@Z` 0x004BFAE0 (witness 0x007CC120): namespace-less, emitted only by that caller.
Object census (evidence/CENSUS_nm.txt): the 21 other landed sources naming either member compiled through llvm-nm; none references either
namespace-less spelling.

## Header (comment only)
`rebuild/include/engine/NGraphicAppearance_CTCGraphicAppearance.h`: the comment put ClearMeshEffect at 0x004BFFC0; it is at 0x004BFE20
(0x004BFFC0 is ClearHighlighted, its five-byte forwarder). Applied by the coordinator from evidence/HEADER.diff after pre; no object changes.

## Coordinator's checks (land_check reports)
- screen ($L/z2): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XK done; no T3 line, live lock or open claim names any of the 4 rows
- results: RESULTS.tsv has one header and one line per row (4)
- stale: orig/ equals HEAD (8 files); head/payload.json equals a fresh payload for all 4 rows
- stale: HEAD graded into headwd/ and pk_all run on all 4 HEAD objects (pk_head_<addr>.tsv)
- lander: 4 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 4 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 4 rows): rows with a missing pair 0 of 4; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker: see c32x_z1's README (two stale expectations from v1n dropped; re-run OK, exactly the 3 expected moves).

## T3_PORT_QUEUE
Two nf296 lines closed (removed): `0x004BFFC0 5-byte jmp owner (_Forward): identity research` (now ClearHighlighted, Ego_r + FableWin) and the
entry-484 unit-4 line whose remaining part was the 0x0079EAA0 / 0x00646709 declarations (now namespaced and calling ClearHighlighted). They were
set aside for the land and restored byte-identically first (R47-2 / R58-2; group's aside.json).

## Open items (queued by the agent)
RESPELL:004bfae0 (self `?Kill@@YIXPAUCParticleSystem@@HH@Z` should be RemoveTintColour); LNK:0064bfba (a pre-existing strict CVectorMap
LowerBound copy, the one duplicate left in LINK_z2); RESPELL:ctbasesingleton4.

## Debt
None.
