# C32V hand-back (2026-12-11): Codex pass 32 return, bucket A

Agent C32V (coordinator account A, brief in the session scratch) ran the remaining landing gates on bucket A of `../verify/ROWS_C32.tsv`
(104 rows that byte-match on repo tools and pass a repo-contract test). Buckets B (62, test port), C (22, no test) and D (22, harness or
gate) were not started: they are **unverified**, not held.

Agent files here: AGENT_NOTES.md, AGENT_HELD.tsv (deciding gate per held row), AGENT_STATUS.tsv (every bucket A row), AGENT_RULINGS_NEEDED.tsv,
AGENT_DEBT.tsv.

## Result for bucket A (104)
| outcome | rows |
|---|---|
| landed (runs r1 / r2 / r3 / r5, `batches/2026-12-11_landing_c32v_*`) | 26 (22 with a test that runs the row; 4 on bytes + a model or body-copy test) |
| gates pass, waits on its caller unit | 1: 0x00A868C0 (T3 nf298: Codex's 7 caller respells 009b4a20 00a85f90 00a85ff0 00a86b30 00a86f60 00a87120 00a87140 need a unit; BOUNDS 0x00A86B10 ready) |
| held | 77 (AGENT_HELD.tsv) |

Held, by deciding gate: strong duplicate in the /FORCE link (LNK2005) 25; tracker unit not built 23; pk_all NEQ 9; test 5; strong extra
definitions 4; naming open 4; Codex's own holds 3; bounds (no next start) 2; asm 1 (0x00ADE080); 0x00BF4570 (FIX, asm) 1.
Each row held on a non-link gate was link-checked only with the narrower triage definer set: clearing its gate does not make it ready.

## Rulings (coordinator, 2026-12-11)
- **R-HOSTMODEL: land.** Model-only tests are accepted as landed (`docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5;
  real-object tests are backlog). A body-copy test compiles the row's own text, so it is no weaker. The four rows (0x00797740, 0x00797750,
  0x0062D190, 0x00DA8BF0) carry a debt line (`test model-only` / `test body-copy`) in their batch records. 0x00766DD0 stays held: a
  test-only switch inside the row source (`FABLE_TEST_AUGMENTATION_MODEL`) is a different question, and no landed row has one.
- **R-STDLEAF: accept.** objcheck9's `leaf:` lines for std instantiations no PDB holds read agree_std in the tracker; the tracker post step is the gate.
- **R-LNK2005-HEADER: hold.** The 25 rows wait for a header unit that moves the landed strong definers onto their headers (one header unit
  per class); each row then needs the full definer-set link check. This is the next agent's scope.
- **R-PK-GSELF: hold.** 0x007FF2F0 waits; the two landed self symbols (0x004509F8, 0x00CD22A4: `??_GCCharString` on 28-B bodies) are
  booked as debt (AGENT_DEBT.tsv) and get fixed in their own unit.
