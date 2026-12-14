# Landing c33n_g05 (2026-12-14): Codex pass 33 naming group g05

Prepared and gated by the naming agent (`pending/2026-12-14_codex_pass33_return/naming/g05/`, copied here as AGENT_README.md); landed by the
coordinator (account A) with `coordinator/c32/land_naming33.sh`.

## Coordinator's checks
- Files: every FILES.tsv entry copied from scratch and equal to its SHA-1.
- Tables: TABLE_CHANGES through apply_table (`logs/apply_table.log`, misses 0); SELF_SYMBOLS / RELABEL / DESCRIPTIVE / LABELS / CATALOG as handed back.
- Regrade on the landed tree, rows + includers, strict leaf: 32 / 32 MATCH or RELOCATION_MATCH with test PASS (`logs/vland.log`).
- pk_all --leaf: 0 NEQ (`logs/pk_*.tsv`).
- Tracker (naming_status before v after): moves 42 expected 42, none unexpected (`logs/tracker.txt`).
