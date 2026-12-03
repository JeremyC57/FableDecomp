# FUNCLET gates (P50AUDIT, 2026-12-03, HEAD FullDecomp de8a43e70f, tables 01:07:02Z, no LANDING_IN_PROGRESS at any grade)

| gate | HEAD | new |
|---|---|---|
| vland non-strict (recheck payload, catalog relabel shadowed) | DIFFER(445v21) PASS (no funclet offset: whole parent graded) | RELOCATION_MATCH PASS |
| vland strict (HEADERS+LEAF+RELOCS) | - | RELOCATION_MATCH PASS |
| landing-faithful recheck (unmodified recheck.py in a shadow root: relabel + row only), ns / strict | - | RELOCATION_MATCH PASS / RELOCATION_MATCH PASS |
| test | PASS | PASS (HEAD test, unchanged) |
| purity | genuine | genuine (no asm / naked / _emit / volatile / pragma) |
| pk_all (funclet mode, strict object) | - | 0 NEQ (C3DVector::Copy EQ at 00c1bff0; ??0C3DVector NOADDR n/a) |
| name_gate | n/a (funclet: no self symbol of its own; the graded symbol is the parent's) | n/a |
| definer link | the row has no code of its own: its object is the parent's TU, unchanged; 0 new definitions | - |
| .drectve / leaf | the parent object is byte-identical (source unchanged); only the slice offset changes | - |
| table | no binding changes (TABLE_CHANGES / HAND empty) | - |
| tracker (base = my HEAD record, work/trk/H.json) | - | 1 move: 01212472 agree_unverified -> agree_std; 0 new or wider splits |
| T3 / holds / claims | none in T3_PORT_QUEUE / HOLDS; newest claim line B `done` | - |
| headers | none | - |
