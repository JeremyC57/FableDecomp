# Landing c32x_a868 (2026-12-11): respell landed 0x00A86B30's Calculate callee to the PDB spelling (unit A868)

Agent C32X, coordinator account A, landing group C32XA (session_kit run_template: land_check pre / land / post). Lands in the same commit as
`batches/2026-12-11_landing_c32x_a868c0` (the new row 0x00A868C0). Agent README: AGENT_README.md.

## Ruling R-A868-CODEX (coordinator, 2026-12-11)
Codex's seven caller respells for 0x00A868C0 (T3 nf298 entry 10) are restructurings, not spelling-only. Only the minimal spelling-only
respell of 0x00A86B30, the one stand-in binder, is used; it is based on HEAD's text. Codex's other changes are listed in AGENT_README.md and not used.

## The change (evidence/RESPELL.diff)
`CPhysicsFacesSegmentBranch::CPhysicsFacesSegmentBranch` (0x00A86B30) declared Calculate as a static of its local derived class with
pointer parameters (stand-in `?Calculate@CPhysicsFacesSegmentBranch@@SI_N...JPAVCPlane@@PAV4@4@Z`). It now declares it on the local
base `CIPhysicsFacesSegmentBase` as a protected static with reference parameters: the Ego_r / FableWin spelling
`?Calculate@CIPhysicsFacesSegmentBase@@KI_N...JAAVCPlane@@AAV4@4@Z`. The bytes are unchanged (pointer and reference pass alike).

| address | grade HEAD plain / strict | grade new plain / strict | test |
|---|---|---|---|
| 0x00A86B30 | RELOCATION_MATCH / HEADER_POLICY | RELOCATION_MATCH / HEADER_POLICY | PASS |

Strict stays HEADER_POLICY as at HEAD (the row models six classes locally; moving it onto engine/ headers was Codex's restructuring, left
out by the ruling). The landing converter accepted the row because the strict grade did not change (ALLOW_HEAD_POLICY).

## Table
`delete ?Calculate@CPhysicsFacesSegmentBranch@@SI... 00a868c0` (witness 0x00A86B30, its only witness). The PDB spelling was already
bound to 0x00A868C0 (witness 0x00A86CD0). The agent wrote the action `remove`; apply_table's word is `delete` (TABLE_CHANGES.agent.tsv).

## Coordinator's checks (land_check reports)
- holds: claim C32XA done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 2 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 2 of 2 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 1 expected moves; agree_pdb 34450, agree_std 5659
- Tracker: the agent's simulation expected 0 moves for this unit alone; the deletion itself moves 0x00A868C0 split_fixable -> agree_pdb
  (its last stand-in spelling is gone). The run's tracker stage read that move as unexpected; re-run with it expected: PASS (logs).
  The new row then moves nothing.
- The T3_PORT_QUEUE line nf298 entry 10 (0x00a868c0) is removed: this unit is that port.

## Debt (unchanged from HEAD)
pk NEQ `??_GCIPhysicsFacesSegmentBase` 0x00A85F90 and `??_GCPhysicsFacesSegmentBranch` 0x00A86F60 (RN564-2 debt lines, NEQ in HEAD's object too).
