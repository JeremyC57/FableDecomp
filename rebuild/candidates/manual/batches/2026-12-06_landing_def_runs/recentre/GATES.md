# runs/recentre -- gates (agent DEF, 2026-12-06)
| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed non-strict (evidence/grades.txt) | MATCH PASS | MATCH PASS |
| vland strict headers + leaf | HEADER_POLICY (GENERIC_STRUCT) | MATCH PASS; one WARN STANDIN_LEAF = the catalog label (relabel.tsv) |
| pk_all --leaf | no copies | 0 NEQ: 2 NOADDR (CCountedPointer<CBase>::operator-> / Get, leafref n / reach n) |
| relocations | - | none |
| old-spelling census | - | no landed source or table line names ?AskHeroQuestion@@YIXPAUS@@@Z |
| tracker dry run (sandbox, no git) | agree_unverified | agree_pdb (only move) |
