# bufstage (NFB2, 2026-12-08): staged proof, HELD -- not for landing alone

Four CSalSwBuffer definers ported onto the shared engine/CSalSwBuffer.h with existing opt-ins only (no header edit), as the first
stack of the buf wave. Each grades MATCH + test PASS, strict headers + strict leaf and non-strict (evidence/GRADE_new_{ns,st}.txt).
Tests are production-linked (no member body in the test; raw storage at the header layout, non-virtual calls).

| address | landed self | SDK self | retail = SDK size |
|---|---|---|---|
| 00c5cf00 | ?CommitWrite@CAudioRingBuffer@@QAEXK@Z | ?Add@CSalSwBuffer@@QAEXI@Z | 32 |
| 00c5cf20 | ?CommitRead@CAudioRingBuffer@@QAEXK@Z | ?Remove@CSalSwBuffer@@QAEXI@Z | 52 |
| 00c5cfd0 | ?ClearChannel@CAudioRingBuffer@@QAEXKK@Z | ?ZeroChannel@CSalSwBuffer@@QAEXII@Z | 58 |
| 00c5cea0 | ?Flush@CAudioRingBuffer@@QAEXXZ | ?Invalidate@CSalSwBuffer@@QAEXXZ | 12 |

Why held: each address keeps a landed user that still emits the old spelling (TABLE_CHANGES.tsv witnesses, all forced self flips or
voice rows of the wave). Landing these alone would leave two names per address. They land with the rest of the wave (R-NFB2-1 (a)), or
not at all under (b). The old pass patterns (INIT_B_OK etc.) are replaced: each new test prints `<addr>_TEST PASS` (00c5cea0 carries a
`// Pass:` line, the others reuse the catalog pattern). Catalog labels: relabel.tsv. Descriptive lines: DESCRIPTIVE_NAMES_STAGED.tsv; wave-time table deletes: TABLE_CHANGES_STAGED.tsv (TABLE_CHANGES.tsv is header-only).
Gates not run (held): pk_all, relsym, tracker, land_check.
