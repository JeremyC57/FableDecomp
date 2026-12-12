# Landing c32x_s2ci (2026-12-12): in-place run s2ci of landing group C32XW

Agent C32X (Codex pass 32 regate), coordinator account A, landing group C32XW (land_cw.sh: session_kit/run_template.sh, land_check
pre / land / post). Agent README: AGENT_README.md.

## Rows (in place)

| address | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x00C1BAB0 | `?GetPitchSendFaders@CSoundPlayParameters@@QBEGXZ` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x00C12940 | `?StartEvent@CSoundEventManager@@QAEPAUCSoundEvent@@JPBUCSoundPlayParameters@@JPAUCDrive...` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |
| 0x00C27D80 | `?MergeByteD@CMaskedChickenSign@@` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |

## Coordinator's checks (land_check reports)
- screen (/tmp/claude-0/s/998039617953/scratchpad/land/C32XW/s2ci): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XW done; no T3 line, live lock or open claim names any of the 3 rows
- results: RESULTS.tsv has one header and one line per row (3)
- stale: orig/ equals HEAD (6 files); head/payload.json equals a fresh payload for all 3 rows
- stale: HEAD graded into headwd/ and pk_all run on all 3 HEAD objects (pk_head_<addr>.tsv)
- lander: 3 landed, 0 held; multi-target lines 20 -> 20
- hand table lines: all 1 HAND_TABLE_CHANGES lines are in the table
- pk_all --leaf on all 3 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 3 rows): rows with a missing pair 0 of 3; control 25 of 25 table lines reproduced (0 through a slot), 0 not
(group) hand table lines: all 1 HAND_TABLE_CHANGES lines are in the table
(group) tracker against base.json: exactly the 1 expected moves; agree_pdb 34507, agree_std 5681

## Shared header (HEADERS.tsv): libpk/CSoundPlayParameters.h `class` -> `struct`, coordinator ruling 2026-12-12
No PDB set names the record; the landed tables spell it U (reloc_bindings 36 U lines against 2 V, both from 0x00C267E0's local class model;
self_symbols 6 U, 0 V); one spelling per class. Approved on condition of a recompile of every landed file that includes the header. The
agent's first hand-back said no landed file did; the coordinator found 33 landed sources and 26 tests through 10 libpk headers. The check
(evidence/HEADER_CHECK.tsv, HEADER_WALK.tsv; agent tools work/incwalk.py, work/objfull.py) covers 61 addresses (58 sources, including 25
Unwind rows that include a parent source, plus 3 test-only addresses): row object bytes SAME 61 / 61, symbol and relocation names SAME
61 / 61, tests PASS -> PASS 61 / 61, plain and strict grades unchanged 61 / 61; 15 test objects differ only in `__FILE__` path strings.
The header edit was applied by land_cw.sh's new MIDHOOK, after the pre stage (which checks orig/ against HEAD) and the base.json dump.

## Table
The one rename (`?GetGroup@` -> `?GetPitchSendFaders@CSoundPlayParameters@@QBEGXZ`, 0x00C1BAB0) has an empty witness so that both witness
lines (00c12940, 00c27d80) keep theirs; land_check refuses such a line in TABLE_CHANGES (land_scripted would drop it), so it moved to
HAND_TABLE_CHANGES.tsv and was applied in the MIDHOOK with apply_table.py (1 replace, 0 misses, multi-target 20 -> 20).

## Debt
None.
