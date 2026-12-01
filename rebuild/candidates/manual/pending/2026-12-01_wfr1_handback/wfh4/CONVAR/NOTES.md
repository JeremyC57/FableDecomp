# WH4A-CONVAR (wfh4, 2026-12-01): F-WB1-CONVAR

- **Landable:** `UNITS/CV1/` (3 rows, one unit: 0x00413480, 0x00413780, 0x00413700; README there has every gate). Headers: `HEADERS/` +
  `HEADERS.diff` (the inline `~CConsoleInputBase` opt-in, new engine/CConsoleVariable.h).
- **Held:** 0x00414F30, `HELD_00414f30/` (graded port + its header opt-in; RESULTS `HELD`). Reason: NF532-4, a gained pick-any
  `??_GCConsoleCommandBase` that reads NEQ at table address 0x00414FC0. RULINGS_NEEDED.tsv RN-WH4A-CV-2 (blocking for the row), -1.
- RN-WH4A-CV-3 (non-blocking): the implicit-constructor scaffolding of 0x00413780.
- Follow-ups: HEADER_QUEUE_ADD.tsv (F-WH4A-CV-1, F-WH4A-CV-2). Locks: all four released (LOCKS.txt).
- `batches/CV1` is the working copy of `UNITS/CV1` (same content). `tools/` = HEAP's kit repointed + job_a.sh .. job_d.sh; `work/` was cleaned.
