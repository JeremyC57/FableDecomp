# AUDITNAMES gates (P50AUDIT, 2026-12-03, HEAD after the p50-QUESTBAR landing, no LANDING_IN_PROGRESS at any counted grade)

Sources unchanged (rows/ = orig/ = HEAD), so the object gates are HEAD's own; they were re-run at the current HEAD anyway.

| gate | 0x00A1CC30 | 0x00A1D6E0 | 0x00A53C50 |
|---|---|---|---|
| vland non-strict (with includers 00a1a0a0 00a1a7e0 00a1ceb0 00a1d290 00a1e370 00a21640 00a21730: all RM/MATCH PASS) | RM PASS | RM PASS | RM PASS |
| vland strict | RM PASS | RM PASS | RM PASS |
| test | PASS (HEAD) | PASS (HEAD) | PASS (HEAD) |
| purity | genuine | genuine | genuine |
| pk_all --leaf (strict objects) | 0 NEQ | 0 NEQ | 0 NEQ; the harness `?Reference@?$CKeyframeMethodReference@...@?A0xd90075ae@@...` NOADDR n/n |
| name_gate HEAD -> with DESCRIPTIVE / LOCAL_OK | FAIL (1) -> FAIL (1): only the pre-existing 00a21640 split (R-WFM4-4 debt as audited); the 013d27b0 / 013d27b4 DEBT lines are gone | FAIL (2) -> FAIL (2): only the pre-existing 0042a34e / 004416e0 splits (R-WFM4-4 debt as audited); 013d27e0 DEBT -> DESC | FAIL (1) LOCAL_CLASS -> **PASS** |
| tracker (base = my H at the current HEAD) | 0139713c, 013d27b0, 013d27b4 agree_unverified -> agree_descriptive | 013d27e0 agree_unverified -> agree_descriptive | none |
| new or wider splits | 0 | 0 | 0 |
| table / headers / definer link | none / none / objects unchanged | same | same |
| T3 / holds / claims | none / none / B `done` | same | same |
