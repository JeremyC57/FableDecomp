# Landing c32x_s2di (2026-12-12): in-place run s2di of landing group C32XV

Agent C32X (Codex pass 32 regate), coordinator account A, landing group C32XV (land_cw.sh: session_kit/run_template.sh, land_check
pre / land / post). Agent README: AGENT_README.md.

## Rows (in place)

| address | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x00992220 | `?Reset@?$CCountedPointer@VCLipSyncDataBank@@@@QAEXPAVCLipSyncDataBank@@@Z` | LEAF_MISMATCH(?Reset@CCountedPointer_00991e10@@QAEXPAX@Z) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

## Coordinator's checks (land_check reports)
- screen (/tmp/claude-0/s/998039617953/scratchpad/land/C32XV/s2di): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XV done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 1 of 1 table lines reproduced (0 through a slot), 0 not
(group) tracker against base.json: exactly the 1 expected moves; agree_pdb 34507, agree_std 5681

## Debt
None.
