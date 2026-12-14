# fix2: remove 15 descriptive_names lines whose symbol carries a placeholder class (table-only)

Codex's DESCRIPTIVE.tsv registered names such as `?MorphToArray@?$PKCTRList@VCUnprovenListItem_012b3a38@@@@UAEXXZ` and
`?IsEqual@CVtable_012b3860@@UBEHPBX0@Z`; naming groups g15 (2 lines) and g17 (13 lines) carried them into `rebuild/oracles/descriptive_names.tsv`.
A descriptive name must say what the thing is (CLAUDE.md: no `Unproven` / `_<addr>` placeholders), and a registry line for a placeholder spelling
claims more than is known. `DETAILS.tsv` lists group, address and symbol.

- `DESCRIPTIVE.tsv`: 15 `remove` lines (the exact current registry lines).
- `EXPECTED_MOVES.tsv`: header only. The tracker already reads these 15 addresses as `standin` (a stand-in marker wins over the registry),
  so removing the lines moves nothing: dry run on HEAD, 0 status moves, 0 spelling-count moves.
- No source, table, self_symbols or catalog change; the rows' code keeps the spellings it has (stand-ins before and after).
The kit drops such rows from later groups (`NEW_IS_STANDIN`); g18 was withdrawn for the same reason.
