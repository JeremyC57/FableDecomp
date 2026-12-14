# Landing c33n_g15 (2026-12-14): Codex pass 33 naming group g15

Prepared and gated by the naming agent (`pending/2026-12-14_codex_pass33_return/naming/g15/`, copied here as AGENT_README.md); landed by the
coordinator (account A) with `coordinator/c32/land_naming33.sh`.

## Coordinator's checks
- Files: every FILES.tsv entry copied from scratch and equal to its SHA-1 (a table-only kit has none and regrades its witness rows).
- Tables: TABLE_CHANGES through apply_table (`logs/apply_table.log`, misses 0); SELF_SYMBOLS / RELABEL / DESCRIPTIVE / LABELS / CATALOG as handed back.
- Regrade on the landed tree, rows + includers, strict leaf: 36 / 36 MATCH or RELOCATION_MATCH with test PASS (`logs/vland.log`); for a table-only kit, the witness rows' grades before and after the change are identical (`logs/grades0.txt` v `logs/grades1.txt`).
- pk_all --leaf: 11 NEQ (`logs/pk_*.tsv`); for a table-only kit, the witness rows' NEQ copies are identical before and after (`logs/pk_neq0.txt` v `logs/pk_neq1.txt`, 11 lines); where rows already carried NEQ copies, the same rows built at HEAD give a superset, none gained (`logs/pk_neq_head.txt` v `logs/pk_neq_new.txt`).
- Tracker (naming_status before v after): moves 14 expected 14, none unexpected (`logs/tracker.txt`).
