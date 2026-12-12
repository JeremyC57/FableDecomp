# Landing c32x_s2bi (2026-12-12): in-place run s2bi of landing group C32XU

Agent C32X (Codex pass 32 regate), coordinator account A, landing group C32XU (land_cw.sh: session_kit/run_template.sh, land_check
pre / land / post). Agent README: AGENT_README.md.

## Rows (in place)

| address | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x00C5EFA0 | `??0CImaAdpcmCodec@@QAE@XZ` | LEAF_MISMATCH(?M@C00c5efa0@@QAEPAU1@XZ) | MATCH | MATCH | PASS |
| 0x00C5EFB0 | `??1CImaAdpcmCodec@@QAE@XZ` | MATCH | MATCH | MATCH | PASS |

## Coordinator's checks (land_check reports)
- screen (/tmp/claude-0/s/998039617953/scratchpad/land/C32XU/s2bi): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XU done; no T3 line, live lock or open claim names any of the 2 rows
- results: RESULTS.tsv has one header and one line per row (2)
- stale: orig/ equals HEAD (4 files); head/payload.json equals a fresh payload for all 2 rows
- stale: HEAD graded into headwd/ and pk_all run on all 2 HEAD objects (pk_head_<addr>.tsv)
- lander: 2 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 2 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 2 rows): rows with a missing pair 0 of 2; control 0 of 0 table lines reproduced (0 through a slot), 0 not
(group) tracker against base.json: exactly the 2 expected moves; agree_pdb 34507, agree_std 5681

## Debt
None.
